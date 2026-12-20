#include "PerksHandler.h"
#include "SettingsLoader.h"
#include "TranslationManager.h"
#include "UIBackend.h"

namespace UIHandler {
    namespace {
        UIHost* ui_host = nullptr;
    }

    void Init() {
        ui_host = UIBackend::Init();
        if(!ui_host){
            logger::error("UI host does not exists, abording");
            return;
        }
        ui_host->Init();
    }

    //Use to minimize or maximize the view of perks selection by key press
    void OnKeyDown() {
        if(!ui_host){
            logger::error("UI host does not exists, abording");
            return;
        }
        ui_host->OnKeyDown();
    }

   
    void OnRevert(){
        if(!ui_host){
            logger::error("UI host does not exists, abording");
            return;
        }
        ui_host->OnRevert();
    };

    void OnLoad(){
        if(!ui_host){
            logger::error("UI host does not exists, abording");
            return;
        }
        ui_host->OnLoad();
    };

    void OnStatsMenuClosed(){
        if(!ui_host){
            logger::error("UI host does not exists, abording");
            return;
        }
        ui_host->OnStatsMenuClosed();
    }

}