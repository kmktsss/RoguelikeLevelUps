#include "SettingsLoader.h"
#include "InputNames.h"
#include <SimpleIni.h>
#include <cstdint>
#include <string>

namespace SettingsLoader {
    namespace {
        constexpr auto PATH = "Data/SKSE/Plugins/RoguelikeLevelUps.ini";

        uint32_t iKeyOpenCloseMenu = 22;
        std::string_view sKeyOpenCloseMenu = "U";
        std::string sLanguage = "ENGLISH"; 
        std::string sUIHost = "PRISMAUI"; 
        std::string sMenuTriggerName = "STATSMENU"; 
    }

    uint32_t GetKeyOpenCloseMenu()
    {
        return iKeyOpenCloseMenu;
    }
    std::string_view GetKeyNameOpenCloseMenu()
    {
        return sKeyOpenCloseMenu;
    }

    const std::string& GetLanguage()
    {
        return sLanguage;
    }
    const std::string& GetUIHost()
    {
        return sUIHost;
    }
    const std::string& GetMenuTriggerName()
    {
        return sMenuTriggerName;
    }
    bool TryParseUInt32(const char* str, uint32_t& out)
    {
        if (!str)
            return false;

        try {
            size_t pos;
            auto value = std::stoul(str, &pos);

            if (str[pos] != '\0')
                return false;

            out = static_cast<uint32_t>(value);
            return true;

        } catch (...) {
            return false;
        }
    }

    void Load()
    {
        CSimpleIniA ini;
        ini.SetUnicode();

        const auto rc = ini.LoadFile(PATH);

        if (rc < SI_OK) {
            logger::warn("INI file not found, using defaults");
            return;
        }

        const char* value = ini.GetValue("General", "iKeyOpenCloseMenu", nullptr);

        uint32_t parsedValue = 0;

        if (TryParseUInt32(value, parsedValue)) {
            iKeyOpenCloseMenu = parsedValue;
            sKeyOpenCloseMenu = InputNames::GetInputName(iKeyOpenCloseMenu);
        } else {
            logger::warn(
                "iKeyOpenCloseMenu is not a number. Using default {}",
                iKeyOpenCloseMenu
            );
        }

        const char* langValue = ini.GetValue("General", "sLanguage", "ENGLISH");
        sLanguage = langValue;

        std::transform(
            sLanguage.begin(),
            sLanguage.end(),
            sLanguage.begin(),
            [](unsigned char c) { return static_cast<char>(std::toupper(c)); }
        );

        const char* UIHostValue = ini.GetValue("General", "sUIHost", "PRISMAUI");
        sUIHost = UIHostValue;

        std::transform(
            sUIHost.begin(),
            sUIHost.end(),
            sUIHost.begin(),
            [](unsigned char c) { return static_cast<char>(std::toupper(c)); }
        );

        const char* menuTriggerNameValue = ini.GetValue("General", "sMenuTriggerName", "STATSMENU");
        sMenuTriggerName = menuTriggerNameValue;

        std::transform(
            sMenuTriggerName.begin(),
            sMenuTriggerName.end(),
            sMenuTriggerName.begin(),
            [](unsigned char c) { return static_cast<char>(std::toupper(c)); }
        );

        logger::info(
            "Settings loaded: iKeyOpenCloseMenu={} sKeyOpenCloseMenu={} sLanguage={} sUIHost={} sMenuTriggerName={}",
            iKeyOpenCloseMenu, sKeyOpenCloseMenu, sLanguage, sUIHost, sMenuTriggerName
        );
    }
}