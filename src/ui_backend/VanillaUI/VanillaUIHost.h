#pragma once
#include "../../ui_backend/UIHost.h"
#include <functional>
#include <vector>

class VanillaUIHost : public UIHost
{
public:
     void Init() override;
     void OnKeyDown() override;
     void OnRevert() override;
     void OnLoad() override;
     void OnStatsMenuClosed() override;
    
    static void ApplySelectedPerk(int perkIndex);
    static void ClosePerkSelectionMenu();
    static void OpenPerkSelectionMenu(
        std::vector<RE::BGSPerk*> chosenPerks
    );
    static std::vector<RE::BGSPerk*> g_pendingPerks;

private:
    static void CheckAndOpenNextSelectionMenu();
};