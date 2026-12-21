#include "MagelightUIHost.h"

#include <atomic>
#include <cstring>
#include <filesystem>
#include <memory>

#include "PerksHandler.h"
#include "SettingsLoader.h"
#include "TranslationManager.h"


uint64_t MagelightUIHost::view = 0;
std::vector<RE::BGSPerk*> MagelightUIHost::g_pendingPerks;
std::function<void()> MagelightUIHost::g_pendingOnSuccess;

namespace {
    using MAGELIGHT_API::ViewId;
   
    constexpr const char* kModId = "RoguelikeLevelUps";
    const MAGELIGHT_API::MagelightApi4* MagelightUI = nullptr;
    MAGELIGHT_API::ModId g_mod = 0; 
    std::atomic<bool> g_isShown{false};  // PrismaUI->IsHidden()

    // Same for PrismaUI
    std::filesystem::path PageFile() {
        wchar_t buf[MAX_PATH]{};
        GetModuleFileNameW(nullptr, buf, MAX_PATH);
        return std::filesystem::path(buf).parent_path() / L"Data" / L"PrismaUI" / L"views" / L"RoguelikeLevelUps" / L"index.html";
    }
    std::string ToUtf8(const std::filesystem::path& p) {
        const auto u = p.u8string();
        return std::string(reinterpret_cast<const char*>(u.data()), u.size());
    }

    bool IsOk(const char* result, const char* exception) {
        return result && std::strcmp(result, "ok") == 0 && (!exception || !*exception);
    }

    bool ViewReady(ViewId v) {
        if (!MagelightUI || !g_mod){
            logger::error("MagelightUI API not initialized");
            return false;
        } 
        if (!MagelightUI->IsViewValid(v)) {
            logger::error("MagelightUI View is not ready");
            return false;
        }
        return true;
    }

    void SetShown(ViewId v, bool shown) {
        MagelightUI->ShowView(v, shown);
        g_isShown = shown;
    }

    void ReleaseUIModeIfOwned() {
        if (MagelightUI && MagelightUI->GetUIModeOwner() == g_mod) MagelightUI->ReleaseUIMode(g_mod);
    }

    void OnHostLog(int level, const char* message, void*) {
        if (level >= 2)
            logger::error("[Magelight] {}", message);
        else if (level == 1)
            logger::warn("[Magelight] {}", message);
        else
            logger::info("[Magelight] {}", message);
    }

    void SendInitialData(ViewId v) {
        nlohmann::json initDataObj = nlohmann::json{
            {"sKeyOpenCloseMenu", SettingsLoader::GetKeyNameOpenCloseMenu()},
            {"avFullNames", PerksHandler::GetAVFullNames()},
            {"translation", TranslationManager::GetTranslation()},
        };
        const std::string jsonStr = initDataObj.dump();
        const std::string jsCall = std::format("RLU_LoadInitialData({})", jsonStr);
        logger::debug("Initial UI data JSON {}", jsonStr);

        MagelightUI->EvalJS(
            v, jsCall.c_str(),
            [](ViewId, const char* result, const char* exception, void*) -> void {
                if (IsOk(result, exception)) {
                    logger::info("Initial UI data loaded correctly");
                } else {
                    logger::error("Error loading initial UI data, result '{}', exception '{}'", result ? result : "",
                                  exception ? exception : "");
                }
            },
            nullptr);
    }
} 

void MagelightUIHost::Init() {
    MagelightUI = MAGELIGHT_API::RequestApi4();
    if (!MagelightUI) {
        logger::warn("Magelight UI is not installed - perk selection menu disabled");
        return;
    }

    // ---- Mod registration ----------------------------------------------------------------
    MAGELIGHT_API::ModDesc md{};
    md.size = sizeof(md);
    md.modId = kModId; 
    md.displayName = "Roguelike Level Ups";
    md.modVersion = MAGELIGHT_API::PackVersion(1, 0, 0);
    md.minHostVersion = MAGELIGHT_API::PackVersion(0, 30, 1); 
    md.onLog = &OnHostLog;
    md.onEvent = [](const MAGELIGHT_API::EventData* ev, void*) -> void {
        using E = MAGELIGHT_API::Event;
        switch (ev->type) {
            case E::ViewDomReady:
                SendInitialData(ev->view);
                break;
            case E::ViewLoadFailed:
                logger::error("Magelight: page failed to load: {}", ev->detail);
                break;
            case E::UIModeRefused:
                logger::warn("Magelight: UI mode refused: {}", ev->detail);
                [[fallthrough]];
            case E::UIModeExited:
                if (ev->view == 0 || ev->view == MagelightUIHost::view)
                    MagelightUI->InvokeJS(MagelightUIHost::view, "RLU_InvokeMinimizeView()");
                break;
            default:
                break;
        }
    };

    const auto regResult = MagelightUI->RegisterMod(&md, &g_mod);
    if (regResult != MAGELIGHT_API::Result::Ok) {
        logger::error("Magelight RegisterMod failed, Result={}", static_cast<int>(regResult));
        MagelightUI = nullptr;
        return;
    }

    // ---- View -----------------------------------------------------------------
    const auto pageFile = PageFile();
    const std::string pagePath = ToUtf8(pageFile);

    MAGELIGHT_API::ViewDesc vd{};
    vd.size = sizeof(vd);
    vd.name = "perks";
    vd.htmlPath = pagePath.c_str();
    vd.fullscreen = true; 
    vd.startVisible = false;                 // PrismaUI->Hide(readyView)
    vd.layer = MAGELIGHT_API::Layer::Panel;  
    vd.onDomReady = nullptr;  // ViewDomReady

    const auto viewResult = MagelightUI->CreateViewEx(g_mod, &vd, &view);
    if (viewResult != MAGELIGHT_API::Result::Ok || !view) {
        logger::error("Magelight CreateViewEx failed: {}", MagelightUI->GetLastErrorMessage(g_mod));
        return;
    }

    MagelightUI->SetEscapeCapture(view, true);
    
    // ---- JSListeners ----
    MagelightUI->RegisterJSListenerEx(
        view, "RLU_MinimizeView",
        [](ViewId, const char* response, void*) -> void {
            if (response && std::strcmp(response, "ok") == 0) {
                MinimizePerkSelectionMenu();  
            } else {
                logger::error("Unknown response received from JSListener: {}", response ? response : "(null)");
            }
        },
        nullptr);

    MagelightUI->RegisterJSListenerEx(
        view, "RLU_SelectPerkIndex",
        [](ViewId, const char* responseIndex, void*) -> void {
            int index = -1;
            try {
                index = std::stoi(responseIndex ? responseIndex : "");
            } catch (...) {
                logger::error("RLU_SelectPerkIndex: bad argument '{}'", responseIndex ? responseIndex : "(null)");
                return;
            }
            auto* boxed = new int(index);
            const auto r = MagelightUI->PostGameTask(
                [](void* user) -> void {
                    std::unique_ptr<int> idx(static_cast<int*>(user));
                    ApplySelectedPerk(*idx);
                },
                boxed);
            if (r != MAGELIGHT_API::Result::Ok) {
                delete boxed;
                logger::error("PostGameTask failed, Result={}", static_cast<int>(r));
            }
        },
        nullptr);
}

void MagelightUIHost::OpenPerkSelectionMenu(std::vector<RE::BGSPerk*> chosenPerks, std::function<void()> onSuccess) {
    if (chosenPerks.empty()) return;
    if (!ViewReady(view)) return;

    g_pendingOnSuccess = std::move(onSuccess);
    g_pendingPerks = std::move(chosenPerks);
    nlohmann::json perksArray = nlohmann::json::array();
    for (auto* perk : g_pendingPerks) {
        perksArray.push_back(PerksHandler::GetPerkData(perk));
    }

    nlohmann::json dataObj = nlohmann::json{
        {"chosenPerks", perksArray},
        {"perkCount", PerksHandler::GetPlayerPerkCount()},
    };
    const std::string jsonStr = dataObj.dump();
    const std::string jsCall = std::format("RLU_UpdatePerksData({})", jsonStr);
    logger::debug("Randomized perks JSON {}", jsonStr);

    MagelightUI->EvalJS(
        view, jsCall.c_str(),
        [](ViewId, const char* result, const char* exception, void*) -> void {
            if (IsOk(result, exception)) {
                if (g_pendingOnSuccess) g_pendingOnSuccess();
            } else {
                logger::error("Error with displaying perks, result '{}', exception '{}'", result ? result : "",
                              exception ? exception : "");
            }
        },
        nullptr);
}

void MagelightUIHost::OnKeyDown() {
    if (!ViewReady(view)) return;
    if (!g_isShown) {  
        logger::debug("MagelightUI View is not ready for a key interaction");
        return;
    }
    const auto owner = MagelightUI->GetUIModeOwner();
    if (owner == g_mod) {
        InvokeMinimizePerkSelectionMenu();
    } else if (owner == 0) {
        InvokeMaximizePerkSelectionMenu();
    } else {
        logger::info("UI mode is held by another mod, ignoring the key");
    }
}

void MagelightUIHost::OnRevert() {
    if (!ViewReady(view)) return;
    ClosePerkSelectionMenu();
    MagelightUI->InvokeJS(view, "RLU_InvokeMinimizeView()");
}

void MagelightUIHost::OnLoad() {
    if (!ViewReady(view)) return;
    int8_t perkCount = PerksHandler::GetPlayerPerkCount();
    if (perkCount > 0) {
        OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection(), InvokeMinimizePerkSelectionMenu);
    }
}

void MagelightUIHost::OnStatsMenuClosed() {
    if (!ViewReady(view)) return;
    int8_t perkCount = PerksHandler::GetPlayerPerkCount();
    if (perkCount > 0) {
        OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection(), InvokeMaximizePerkSelectionMenu);
    }
}

void MagelightUIHost::ClosePerkSelectionMenu() {
    ReleaseUIModeIfOwned();
    SetShown(view, false);
}

void MagelightUIHost::MinimizePerkSelectionMenu() { ReleaseUIModeIfOwned(); }

void MagelightUIHost::InvokeMinimizePerkSelectionMenu() {
    MagelightUI->EvalJS(
        view, "RLU_InvokeMinimizeView()",
        [](MAGELIGHT_API::ViewId v, const char* result, const char* exception, void*) -> void {
            if (!MagelightUI) return;
            if (IsOk(result, exception)) {
                SetShown(v, true);
                ReleaseUIModeIfOwned();
            } else {
                logger::error("Error with minimizing the view, result '{}', exception '{}'", result ? result : "",
                              exception ? exception : "");
            }
        },
        nullptr);
}

void MagelightUIHost::InvokeMaximizePerkSelectionMenu() {
    MagelightUI->EvalJS(
        view, "RLU_InvokeMaximizeView()",
        [](ViewId v, const char* result, const char* exception, void*) -> void {
            if (!IsOk(result, exception)) {
                logger::error("Error with maximizing the view, result '{}', exception '{}'", result ? result : "",
                              exception ? exception : "");
                return;
            }
            SetShown(v, true);
            const auto r = MagelightUI->RequestUIMode(v, MAGELIGHT_API::kUIModeFlagPause);
            if (r != MAGELIGHT_API::Result::Ok) {  
                logger::warn("RequestUIMode failed, Result={}: {}", static_cast<int>(r),
                             MagelightUI->GetLastErrorMessage(g_mod));
                MagelightUI->InvokeJS(v, "RLU_InvokeMinimizeView()");
            }
        },
        nullptr);
}

void MagelightUIHost::CheckAndOpenNextSelectionMenu() {
    std::int8_t playerPerkCount = PerksHandler::GetPlayerPerkCount();
    if (playerPerkCount > 0) {
        OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection(), InvokeMaximizePerkSelectionMenu);
    } else {
        ClosePerkSelectionMenu();
    }
}

void MagelightUIHost::ApplySelectedPerk(int perk_index) {
    if (perk_index < 0 || perk_index >= static_cast<int>(g_pendingPerks.size())) {
        logger::error("Error trying to apply selected perk, out of pending perks range, quiting {}", perk_index);
    } else {
        PerksHandler::PlayerLearnPerk(g_pendingPerks.at(perk_index));
    }
    // If perk points left
    CheckAndOpenNextSelectionMenu();
}