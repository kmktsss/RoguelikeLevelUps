#pragma once
#include "PrismaUI_API.h"
#include <nlohmann/json.hpp>

namespace PrismaUIHandler {
   void OpenPerkSelectionMenu(std::vector<RE::BGSPerk*> chosenPerks,std::function<void()> onSuccess = nullptr);
   void InitPerkSelectionView();
   void OnKeyDown();
   void OnRevert();
   void OnLoad();
   void OnStatsMenuClosed();
}