#pragma once
#include <nlohmann/json.hpp>

namespace TranslationManager {
    void Init();
    const nlohmann::json& GetTranslation();
    std::string Translate(std::string_view key);
}