#pragma once
#include <nlohmann/json.hpp>

namespace TranslationManager {
    void Init();
    const nlohmann::json& GetTranslation();
}