#pragma once
#include "../../ui_backend/UIHost.h"
#include "../../ui_api/PrismaUI_API.h"
#include <functional>
#include <vector>

class PrismaUIHost : public UIHost
{
public:
     void Init() override;
     void OnKeyDown() override;
     void OnRevert() override;
     void OnLoad() override;
     void OnStatsMenuClosed() override;

private:
    static PRISMA_UI_API::IVPrismaUI1* PrismaUI;
    static PrismaView view;

    static std::vector<RE::BGSPerk*> g_pendingPerks;
    static std::function<void()> g_pendingOnSuccess;
    static void OnMinimizeResponse(const char* respond);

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