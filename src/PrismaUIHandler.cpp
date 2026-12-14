#include "PrismaUIHandler.h"

#include "PerksHandler.h"
#include "SettingsLoader.h"
#include "TranslationManager.h"

void to_json(nlohmann::json& j, const PerkData& p) {
    j = nlohmann::json{{"name", p.name},          {"actorValue", p.actorValue},
                       {"cost", p.cost},          {"description", p.description},
                       {"thisRank", p.thisRank},  {"maxRank", p.maxRank},
                       {"nextPerks", p.nextPerks}};
}

struct InitialUIData {
    std::string sKeyOpenCloseMenu;
};

namespace PrismaUIHandler {
    namespace {
        PRISMA_UI_API::IVPrismaUI1* PrismaUI = nullptr;
        PrismaView view;
        std::vector<RE::BGSPerk*> g_pendingPerks;
        std::function<void()> g_pendingOnSuccess = nullptr;

        void ClosePerkSelectionMenu() {
            PrismaUI->Unfocus(view);
            PrismaUI->Hide(view);
        };

        void MinimizePerkSelectionMenu() { 
            PrismaUI->Unfocus(view); 
        };
       
        void InvokeMinimizePerkSelectionMenu() {
            std::string jsCall = std::format("PrismaUIInvokeMinimizeView()");
            PrismaUI->Invoke(view, jsCall.c_str(), [](const char* respond) -> void {
                if (std::strcmp(respond, "ok") == 0) {
                    PrismaUI->Show(view);
                    PrismaUI->Unfocus(view);
                } else {
                    logger::error("Error with maximizing the view, respond is {}", respond);
                }
            });
        };

        void InvokeMaximizePerkSelectionMenu() {
            std::string jsCall = std::format("PrismaUIInvokeMaximizeView()");
            PrismaUI->Invoke(view, jsCall.c_str(), [](const char* respond) -> void {
                if (std::strcmp(respond, "ok") == 0) {
                    PrismaUI->Show(view);
                    PrismaUI->Focus(view, true);
                } else {
                    logger::error("Error with maximizing the view, respond is {}", respond);
                }
            });
        };

       
        void CheckAndOpenNextSelectionMenu(){
            std::int8_t playerPerkCount = PerksHandler::GetPlayerPerkCount();
            if(playerPerkCount > 0){
                OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection(),InvokeMaximizePerkSelectionMenu);
            }else{
                ClosePerkSelectionMenu();
            }
        }

        void ApplySelectedPerk(int perk_index) {
            if (perk_index < 0 || perk_index >= static_cast<int>(g_pendingPerks.size())) {
                logger::error("Error trying to apply selected perk, out of pending perks range, quiting {}",
                              perk_index);
            } else {
                PerksHandler::PlayerLearnPerk(g_pendingPerks.at(perk_index));
                
            }
            // If perk points left
            CheckAndOpenNextSelectionMenu();
           
        };
    }

    void InitPerkSelectionView() {
        PrismaUI = PRISMA_UI_API::RequestPluginAPI<PRISMA_UI_API::IVPrismaUI1>();

        view = PrismaUI->CreateView("RoguelikeLevelUps/index.html", [](PrismaView readyView) -> void {
            PrismaUI->Hide(readyView);

            // Register JSListener for minimize view
            PrismaUI->RegisterJSListener(readyView, "PrismaUIMinimizeView", [](const char* response) -> void {
                std::string action = response;
                if (action == "ok") {
                    MinimizePerkSelectionMenu();
                } else {
                    SKSE::log::error("Unknown response recieved from JSListener: {}", response);
                }
            });

            // Register JSListener for perk select
            PrismaUI->RegisterJSListener(readyView, "PrismaUISelectPerkIndex", [](const char* response_index) -> void {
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
            std::string jsCall = std::format("PrismaUILoadInitialData({})", jsonStr);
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

    void OpenPerkSelectionMenu(std::vector<RE::BGSPerk*> chosenPerks, std::function<void()> onSuccess) {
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
        std::string jsCall = std::format("PrismaUIUpdatePerksData({})", jsonStr);

        logger::debug("Randomized perks JSON {}", jsonStr);

        PrismaUI->Invoke(view, jsCall.c_str(), [](const char* respond) -> void {
            if (std::strcmp(respond, "ok") == 0) {
                if(g_pendingOnSuccess) g_pendingOnSuccess();
            } else {
                logger::error("Error with displaying perks, respond is {}", respond);
            }
        });
    }
    void OnKeyDown() {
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

   
    void OnRevert(){
        if (!PrismaUI->IsValid(view)) {
            logger::error("PrismaUI View is not ready");
            return;
        }
        ClosePerkSelectionMenu();
        std::string jsCall = std::format("PrismaUIInvokeMinimizeView()");
        PrismaUI->Invoke(view, jsCall.c_str());
    };
    void OnLoad(){
        if (!PrismaUI->IsValid(view)) {
            logger::error("PrismaUI View is not ready");
            return;
        }
        int8_t perkCount = PerksHandler::GetPlayerPerkCount();
        if(perkCount > 0){
           OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection(),InvokeMinimizePerkSelectionMenu);
        }
    };
    void OnStatsMenuClosed(){
        if (!PrismaUI->IsValid(view)) {
            logger::error("PrismaUI View is not ready");
            return;
        }
        int8_t perkCount = PerksHandler::GetPlayerPerkCount();
        if(perkCount > 0){
            OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection(),InvokeMaximizePerkSelectionMenu);
        }
    }

}