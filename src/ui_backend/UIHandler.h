#pragma once

#include <nlohmann/json.hpp>

namespace UIHandler {
   void Init();
   void OnKeyDown();
   void OnStatsMenuClosed();
   void OnRevert();
   void OnLoad();
}