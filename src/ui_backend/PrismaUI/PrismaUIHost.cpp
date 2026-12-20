#include "PrismaUIHost.h"
#include "PerksHandler.h"
#include "SettingsLoader.h"
#include "TranslationManager.h"

void to_json(nlohmann::json& j, const PerkData& p) {
    j = nlohmann::json{{"name", p.name},          {"actorValue", p.actorValue},
                       {"cost", p.cost},          {"description", p.description},
                       {"thisRank", p.thisRank},  {"maxRank", p.maxRank},
                       {"nextPerks", p.nextPerks}};
}

PRISMA_UI_API::IVPrismaUI1* PrismaUIHost::PrismaUI = nullptr;
uint64_t PrismaUIHost::view = 0;
std::vector<RE::BGSPerk*> PrismaUIHost::g_pendingPerks;
std::function<void()> PrismaUIHost::g_pendingOnSuccess;

void PrismaUIHost::Init() {
    PrismaUI = PRISMA_UI_API::RequestPluginAPI<PRISMA_UI_API::IVPrismaUI1>();

    view = PrismaUI->CreateView("RoguelikeLevelUps/index.html", [](PrismaView readyView) -> void {
        PrismaUI->Hide(readyView);

        // Register JSListener for minimize view
        PrismaUI->RegisterJSListener(readyView, "RLU_MinimizeView", [](const char* response) -> void {
            std::string action = response;
            if (action == "ok") {
                MinimizePerkSelectionMenu();
            } else {
                SKSE::log::error("Unknown response recieved from JSListener: {}", response);
            }
        });

        // Register JSListener for perk select
        PrismaUI->RegisterJSListener(readyView, "RLU_SelectPerkIndex", [](const char* response_index) -> void {
            int index = std::stoi(response_index);
            ApplySelectedPerk(index);
        });

        // Load initial static data
        nlohmann::json initDataObj = nlohmann::json{
            {"sKeyOpenCloseMenu", SettingsLoader::GetKeyNameOpenCloseMenu()},
            {"avFullNames", PerksHandler::GetAVFullNames()},
            {"translation", TranslationManager::GetTranslation()},
        };
        std::string jsonStr = initDataObj.dump();
        std::string jsCall = std::format("RLU_LoadInitialData({})", jsonStr);
        logger::debug("Initail UI data JSON {}", jsonStr);
        PrismaUI->Invoke(view, jsCall.c_str(), [](const char* respond) -> void {
            if (std::strcmp(respond, "ok") == 0) {
                logger::info("Initial UI data loaded correctly");
            } else {
                logger::error("Error loading initial UI data, respond is {}", respond);
            }
        });
    });
}

void PrismaUIHost::OpenPerkSelectionMenu(std::vector<RE::BGSPerk*> chosenPerks, std::function<void()> onSuccess) {
    if (chosenPerks.empty()) return;
    if (!PrismaUI) {
        logger::error("PrismaUI API not initialized");
        return;
    }
    if (!PrismaUI->IsValid(view)) {
        logger::error("PrismaUI View is not ready");
        return;
    }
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
    std::string jsonStr = dataObj.dump();
    std::string jsCall = std::format("RLU_UpdatePerksData({})", jsonStr);

    logger::debug("Randomized perks JSON {}", jsonStr);

    PrismaUI->Invoke(view, jsCall.c_str(), [](const char* respond) -> void {
        if (std::strcmp(respond, "ok") == 0) {
            if (g_pendingOnSuccess) g_pendingOnSuccess();
        } else {
            logger::error("Error with displaying perks, respond is {}", respond);
        }
    });
}

void PrismaUIHost::OnKeyDown() {
    if (!PrismaUI->IsValid(view)) {
        logger::error("PrismaUI View is not ready");
        return;
    }
    if (PrismaUI->IsHidden(view)) {
        logger::debug("PrismaUI View is not ready for a key interaction");
        return;
    }
    if (PrismaUI->HasFocus(view)) {
        InvokeMinimizePerkSelectionMenu();
    } else {
        InvokeMaximizePerkSelectionMenu();
    }
}
void PrismaUIHost::OnRevert() {
    if (!PrismaUI->IsValid(view)) {
        logger::error("PrismaUI View is not ready");
        return;
    }
    ClosePerkSelectionMenu();
    std::string jsCall = std::format("RLU_InvokeMinimizeView()");
    PrismaUI->Invoke(view, jsCall.c_str());
};
void PrismaUIHost::OnLoad() {
    if (!PrismaUI->IsValid(view)) {
        logger::error("PrismaUI View is not ready");
        return;
    }
    int8_t perkCount = PerksHandler::GetPlayerPerkCount();
    if (perkCount > 0) {
        OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection(), InvokeMinimizePerkSelectionMenu);
    }
};
void PrismaUIHost::OnStatsMenuClosed() {
    if (!PrismaUI->IsValid(view)) {
        logger::error("PrismaUI View is not ready");
        return;
    }
    int8_t perkCount = PerksHandler::GetPlayerPerkCount();
    if (perkCount > 0) {
        OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection(), InvokeMaximizePerkSelectionMenu);
    }
}

void PrismaUIHost::ClosePerkSelectionMenu() {
    PrismaUI->Unfocus(view);
    PrismaUI->Hide(view);
};
void PrismaUIHost::MinimizePerkSelectionMenu() { PrismaUI->Unfocus(view); };

void PrismaUIHost::OnMinimizeResponse(const char* respond) {
    if (!PrismaUI) {
        return;
    }
    if (std::strcmp(respond, "ok") == 0) {
        PrismaUI->Show(view);
        PrismaUI->Unfocus(view);
    } else {
        logger::error("Error with minimizing the view, respond is {}", respond);
    }
}

void PrismaUIHost::InvokeMinimizePerkSelectionMenu() {
    std::string jsCall = std::format("RLU_InvokeMinimizeView()");
    PrismaUI->Invoke(view, jsCall.c_str(), &PrismaUIHost::OnMinimizeResponse);
};

void PrismaUIHost::InvokeMaximizePerkSelectionMenu() {
    std::string jsCall = std::format("RLU_InvokeMaximizeView()");
    PrismaUI->Invoke(view, jsCall.c_str(), [](const char* respond) -> void {
        if (std::strcmp(respond, "ok") == 0) {
            PrismaUI->Show(view);
            PrismaUI->Focus(view, true);
        } else {
            logger::error("Error with maximizing the view, respond is {}", respond);
        }
    });
};

void PrismaUIHost::CheckAndOpenNextSelectionMenu() {
    std::int8_t playerPerkCount = PerksHandler::GetPlayerPerkCount();
    if (playerPerkCount > 0) {
        OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection(), InvokeMaximizePerkSelectionMenu);
    } else {
        ClosePerkSelectionMenu();
    }
}

void PrismaUIHost::ApplySelectedPerk(int perk_index) {
    if (perk_index < 0 || perk_index >= static_cast<int>(g_pendingPerks.size())) {
        logger::error("Error trying to apply selected perk, out of pending perks range, quiting {}", perk_index);
    } else {
        PerksHandler::PlayerLearnPerk(g_pendingPerks.at(perk_index));
    }
    // If perk points left
    CheckAndOpenNextSelectionMenu();
};