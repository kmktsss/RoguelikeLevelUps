#include "UIBackend.h"

#include <Windows.h>
#include <string_view>
#include <algorithm>
#include <cctype>
#include <memory>
#include <set>
#include <string>

#include "./PrismaUI/PrismaUIHost.h"
#include "./MagelightUI/MagelightUIHost.h"
#include "./VanillaUI/VanillaUIHost.h"
#include "SettingsLoader.h"
#include "UIHost.h"

enum class UIBackendHost {
    PrismaUI,
    MagelightUI,
    Vanilla
};

namespace UIBackend {
    namespace {
        std::unique_ptr<UIHost> ui_host;

        std::set<UIBackendHost> available_hosts;

        bool IsPrismaUIAvailable()
        {
            return GetModuleHandleW(L"PrismaUI.dll") != nullptr;
        }

        bool IsMagelightUIAvailable()
        {
            return GetModuleHandleW(L"Magelight.dll") != nullptr;
        }


        void CheckUIBackendHosts()
        {
            available_hosts.clear();

            if (IsPrismaUIAvailable()) {
                logger::info("PrismaUI.dll detected");
                available_hosts.insert(UIBackendHost::PrismaUI);
            }

            if (IsMagelightUIAvailable()) {
                logger::info("Magelight.dll detected");
                available_hosts.insert(UIBackendHost::MagelightUI);
            }

            // Vanilla is always available.
            available_hosts.insert(UIBackendHost::Vanilla);
        }

        void GetAutoUIBackendHost()
        {
            if (available_hosts.contains(UIBackendHost::PrismaUI)) {
                ui_host = std::make_unique<PrismaUIHost>();
                logger::info("Using PrismaUI backend");
            }
            else if (available_hosts.contains(UIBackendHost::MagelightUI)) {
                ui_host = std::make_unique<MagelightUIHost>();
                logger::info("Using MagelightUI backend");
            }
            else {
                ui_host = std::make_unique<VanillaUIHost>();
                logger::info("Using Vanilla backend");
            }
        }

        void GetUIBackendHost()
        {
            //ini settings 
            auto preferred = SettingsLoader::GetUIHost();

            if (preferred == "PRISMAUI") {
                if (available_hosts.contains(UIBackendHost::PrismaUI)) {
                    ui_host = std::make_unique<PrismaUIHost>();
                    logger::info("Using preferred PrismaUI backend for UI");
                    return;
                }

                logger::warn("PrismaUI requested but unavailable");
            }
            else if (preferred == "MAGELIGHTUI") {
                if (available_hosts.contains(UIBackendHost::MagelightUI)) {
                    ui_host = std::make_unique<MagelightUIHost>();
                    logger::info("Using preferred MagelightUI backend for UI");
                    return;
                }

                logger::warn("MagelightUI requested but unavailable");
            }
            else if (preferred == "VANILLA") {
                ui_host = std::make_unique<VanillaUIHost>();
                logger::info("Using preferred Vanilla backend for UI");
                return;
            }
            else if (preferred == "AUTO") {
                logger::info("Using automatic backend detection for UI");
            }
            else {
                logger::warn("Invalid UI backend preference, using automatic detection for UI");
            }

            GetAutoUIBackendHost();
        }
    }

    UIHost* Init()
    {
        CheckUIBackendHosts();
        GetUIBackendHost();
        return ui_host.get();
    }

    UIHost* GetHost()
    {
        return ui_host.get();
    }
}