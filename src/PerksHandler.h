#pragma once

#include <unordered_set>
#include <unordered_map>

struct PerkData {
    RE::BGSPerk* source = nullptr;
    std::string name;
    std::string actorValue;
    float cost = 0.0f;
    std::string description;
    int thisRank = 1;
    int maxRank = 1;
    std::vector<PerkData> nextPerks;
};

namespace PerksHandler {
    using PerkMap = std::unordered_map<RE::ActorValue, std::unordered_set<RE::BGSPerk*>>;
    extern PerkMap perkDatabase;
    PerkData GetPerkData(RE::BGSPerk* perk);
    void ProcessPerks();
    std::vector<RE::BGSPerk*> GetAvailablePerks(RE::PlayerCharacter* player);
    std::unordered_map<std::string, std::string> GetAVFullNames();
    void PlayerLearnPerk(RE::BGSPerk* perk);
    std::vector<RE::BGSPerk*> GeneratePRandomPerkSelection();
    std::int8_t GetPlayerPerkCount();
    void OnRevert();
}