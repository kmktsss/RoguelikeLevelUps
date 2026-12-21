#include "TranslationManager.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <format>
#include <fstream>

#include "SettingsLoader.h"

namespace TranslationManager {
    namespace {
        nlohmann::json translations;

        constexpr auto kModName = "RoguelikeLevelUps";
        constexpr auto kTranslationsDir = "Data/SKSE/Plugins/RoguelikeLevelUps/Translations";

        nlohmann::json LoadJsonFile(const std::filesystem::path& path) {
            if (!std::filesystem::exists(path)) {
                logger::warn("Translation file does not exist: {}", path.string());
                return {};
            }

            std::ifstream file(path);
            if (!file.is_open()) {
                logger::error("Failed to open translation file: {}", path.string());
                return {};
            }

            try {
                nlohmann::json j;
                file >> j;

                if (!j.is_object()) {
                    logger::error("Translation file is not a JSON object: {}", path.string());
                    return {};
                }

                return j;
            } catch (const std::exception& e) {
                logger::error("Failed to parse translation file {}: {}", path.string(), e.what());
                return {};
            }
        }

        std::string GetGameLanguage() {
            const auto ini = RE::INISettingCollection::GetSingleton();

            if (!ini) {
                return "ENGLISH";
            }

            const auto setting = ini->GetSetting("sLanguage:General");

            if (!setting || setting->GetType() != RE::Setting::Type::kString) {
                return "ENGLISH";
            }

            std::string lang = setting->data.s;

            std::transform(lang.begin(), lang.end(), lang.begin(),
                           [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

            return lang;
        }
    }

    void Init() {
        const std::filesystem::path dir(kTranslationsDir);

        const std::string lang = SettingsLoader::GetLanguage();

        logger::info("Translation language: {}", lang);

        auto LoadLanguage = [&](std::string_view language) {
            return LoadJsonFile(dir / std::format("{}_{}.json", kModName, language));
        };

        translations = LoadLanguage(lang);

        if (translations.empty() && lang != "ENGLISH") {
            logger::warn("Translation for '{}' not found. Falling back to English.", lang);

            translations = LoadLanguage("ENGLISH");
        }

        if (translations.empty()) {
            logger::error("Failed to load any translation files.");
        } else {
            logger::info("Translation loaded successfully.");
        }
    }

    const nlohmann::json& GetTranslation() { return translations; }
    std::string Translate(std::string_view key) {
        const std::string keyStr(key);

        if (translations.contains(keyStr) && translations[keyStr].is_string()) {
            return translations[keyStr].get<std::string>();
        }

        logger::warn("Missing translation: {}", keyStr);

        return keyStr;
    }
}