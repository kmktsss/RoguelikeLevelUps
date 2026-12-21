#pragma once
#include "../../ui_backend/UIHost.h"
#include "../../ui_api/MagelightUI_API.h"
#include <functional>
#include <vector>

class MagelightUIHost : public UIHost
{
public:
     void Init() override;
     void OnKeyDown() override;
     void OnRevert() override;
     void OnLoad() override;
     void OnStatsMenuClosed() override;

private:
    static MAGELIGHT_API::ViewId view;
    static std::vector<RE::BGSPerk*> g_pendingPerks;
    static std::function<void()> g_pendingOnSuccess;

    static void ClosePerkSelectionMenu();
    static void MinimizePerkSelectionMenu();

    static void InvokeMinimizePerkSelectionMenu();
    static void InvokeMaximizePerkSelectionMenu();

    static void CheckAndOpenNextSelectionMenu();
    static void ApplySelectedPerk(int perkIndex);
    static void OpenPerkSelectionMenu(
        std::vector<RE::BGSPerk*> chosenPerks,
        std::function<void()> onSuccess
    );
};