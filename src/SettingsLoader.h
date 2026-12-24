#pragma once

namespace SettingsLoader {
    void Load();

    uint32_t GetKeyOpenCloseMenu();
    std::string_view GetKeyNameOpenCloseMenu();

    const std::string& GetLanguage(); 
    const std::string& GetUIHost(); 
    const std::string& GetMenuTriggerName();
}