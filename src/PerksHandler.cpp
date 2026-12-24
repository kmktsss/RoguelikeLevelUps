#include "PerksHandler.h"

#include <nlohmann/json.hpp>

#include "prng.h"

using PerkDataMap = std::unordered_map<RE::BGSPerk*, PerkData>;
using PerkMap = std::unordered_map<RE::ActorValue, std::vector<RE::BGSPerk*>>;
void to_json(nlohmann::json& j, const PerkData& p) {
    j = nlohmann::json{{"name", p.name},          {"actorValue", p.actorValue},
                       {"cost", p.cost},          {"description", p.description},
                       {"thisRank", p.thisRank},  {"maxRank", p.maxRank},
                       {"nextPerks", p.nextPerks}};
}

namespace PerksHandler {
    namespace {
        // possible ui issues for more than 5
        int PRandPerkCount = 4;
        bool isPendingPerks = false;
        std::vector<RE::BGSPerk*> cashedPerks;
        // After initial data build because of thisRank
        void BuildChildrenAndFillNextPerks(PerkDataMap& allPerks) {
            for (auto& [perkPtr, data] : allPerks) {
                for (auto* cond = perkPtr->perkConditions.head; cond; cond = cond->next) {
                    if (cond->data.functionData.function == RE::FUNCTION_DATA::FunctionID::kHasPerk) {
                        auto* requiredPerk = static_cast<RE::BGSPerk*>(cond->data.functionData.params[0]);
                        // Skipping thisRank not equal 1 because perk ranks don't unlock new perks in the tree;
                        if (data.thisRank != 1) continue;
                        if (!requiredPerk) continue;
                        auto parentIt = allPerks.find(requiredPerk);
                        if (parentIt != allPerks.end()) {
                            parentIt->second.nextPerks.push_back(data);
                        }
                    }
                }
            }
        }

        std::vector<RE::BGSPerk*> CollectNextPerks(RE::BGSPerk* perk) {
            std::vector<RE::BGSPerk*> result;

            RE::BGSPerk* currPerk = perk;
            std::unordered_set<RE::BGSPerk*> visited;

            while (currPerk) {
                if (visited.contains(currPerk)) {
                    logger::error("Infinite nextPerk loop detected. Perk: {} ({:08X})", currPerk->GetFullName(),
                                  currPerk->formID);
                    break;
                }
                visited.insert(currPerk);
                result.push_back(currPerk);
                currPerk = currPerk->nextPerk;
            }

            return result;
        }

        void BuildChainPerkData(RE::BGSPerk* chainHead, const char* avNameStr, PerkDataMap& out) {
            auto chain = CollectNextPerks(chainHead);
            int maxRank = static_cast<int>(chain.size());

            for (int i = 0; i < maxRank; ++i) {
                RE::BGSPerk* rankPerk = chain[i];
                PerkData data;
                data.source = rankPerk;
                data.name = rankPerk->GetFullName();
                data.actorValue = avNameStr;
                data.thisRank = i + 1;
                data.maxRank = maxRank;
                RE::BSString descOut;
                rankPerk->GetDescription(descOut, rankPerk);
                data.description = descOut.c_str();

                data.cost = 0;

                for (auto* cond = rankPerk->perkConditions.head; cond; cond = cond->next) {
                    if (cond->data.functionData.function == RE::FUNCTION_DATA::FunctionID::kGetBaseActorValue) {
                        float requiredValue = cond->data.comparisonValue.f;
                        data.cost = requiredValue;
                        break;
                    }
                }

                out[rankPerk] = std::move(data);
            }
        }

        const std::vector<std::tuple<const char*, RE::ActorValue, RE::ActorValueInfo*>>& GetSkills() {
            static const std::vector<std::tuple<const char*, RE::ActorValue, RE::ActorValueInfo*>> skills = {
                {"Alchemy", RE::ActorValue::kAlchemy, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x456)},
                {"Block", RE::ActorValue::kBlock, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x44F)},
                {"Lockpicking", RE::ActorValue::kLockpicking, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x454)},
                {"Restoration", RE::ActorValue::kRestoration, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x45C)},
                {"TwoHanded", RE::ActorValue::kTwoHanded, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x44D)},
                {"Enchanting", RE::ActorValue::kEnchanting, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x45D)},
                {"Alteration", RE::ActorValue::kAlteration, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x458)},
                {"Illusion", RE::ActorValue::kIllusion, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x45B)},
                {"Pickpocket", RE::ActorValue::kPickpocket, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x453)},
                {"Conjuration", RE::ActorValue::kConjuration, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x459)},
                {"Speech", RE::ActorValue::kSpeech, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x457)},
                {"Smithing", RE::ActorValue::kSmithing, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x450)},
                {"LightArmor", RE::ActorValue::kLightArmor, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x452)},
                {"OneHanded", RE::ActorValue::kOneHanded, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x44C)},
                {"Destruction", RE::ActorValue::kDestruction, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x45A)},
                {"Sneak", RE::ActorValue::kSneak, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x455)},
                {"Archery", RE::ActorValue::kArchery, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x44E)},
                {"HeavyArmor", RE::ActorValue::kHeavyArmor, RE::TESForm::LookupByID<RE::ActorValueInfo>(0x451)}};
            return skills;
        }

        void TraversePerkNode(RE::BGSSkillPerkTreeNode* node, std::unordered_set<RE::BGSPerk*>& out) {
            if (!node) return;

            if (node->perk) {
                auto chain = CollectNextPerks(node->perk);
                out.insert(chain.begin(), chain.end());
            }

            for (auto* child : node->children) {
                TraversePerkNode(child, out);
            }
        }

        std::unordered_set<RE::BGSPerk*> CollectPerks(RE::ActorValueInfo* avToProcess) {
            std::unordered_set<RE::BGSPerk*> uniquePerks;

            if (!avToProcess || !avToProcess->perkTree) return {};

            TraversePerkNode(avToProcess->perkTree, uniquePerks);
            return uniquePerks;
        }
        void TraversePerkNodeForData(RE::BGSSkillPerkTreeNode* node, const char* avNameStr, PerkDataMap& out) {
            if (!node) return;

            if (node->perk) {
                BuildChainPerkData(node->perk, avNameStr, out);
            }

            for (auto* child : node->children) {
                TraversePerkNodeForData(child, avNameStr, out);
            }
        }
    }
    std::unordered_map<std::string, std::string> avFullNames;
    PerkMap perkDatabase;
    PerkDataMap perkDataDatabase;

    std::unordered_map<std::string, std::string> GetAVFullNames() { return avFullNames; }
    std::unordered_set<RE::BGSPerk*> GetAvailablePerksForSkill(RE::PlayerCharacter* player,
                                                               const std::unordered_set<RE::BGSPerk*>& perks) {
        std::unordered_set<RE::BGSPerk*> result;

        for (auto perk : perks) {
            if (!perk) continue;
            if (player->HasPerk(perk)) continue;
            if (perk->perkConditions.IsTrue(player, nullptr)) {
                result.insert(perk);
                // logger::info("Condition MET for perk: {}", perk->GetFullName());
            } else {
                // logger::info("Condition NOT met for perk: {}", perk->GetFullName());
            }
        }

        return result;
    }

    std::vector<RE::BGSPerk*> GetAvailablePerks(RE::PlayerCharacter* player) {
        std::vector<RE::BGSPerk*> result;
        if (!player) return result;

        for (auto& [av, perks] : perkDatabase) {
            auto availablePerks = GetAvailablePerksForSkill(player, perks);
            result.insert(result.end(), availablePerks.begin(), availablePerks.end());
        }
        return result;
    }

    void ProcessPerks() {
        perkDataDatabase.clear();
        perkDatabase.clear();
        avFullNames.clear();

        for (auto& [name, av, av_tesform] : GetSkills()) {
            if (!av_tesform) {
                logger::error("Failed to lookup ActorValueInfo for {}", name);
                continue;
            }

            avFullNames[name] = av_tesform->GetFullName();

            auto perks = CollectPerks(av_tesform);
            perkDatabase[av] = perks;
            TraversePerkNodeForData(av_tesform->perkTree, name, perkDataDatabase);
        }

        BuildChildrenAndFillNextPerks(perkDataDatabase);
        logger::info("Total Perks found: {}", perkDataDatabase.size());

        for (auto& [perkPtr, data] : perkDataDatabase) {
            logger::debug("[{}] {} | AV: {} | cost: {} | rank {}/{} | nextPerks: {}", perkPtr->GetFormID(), data.name,
                          data.actorValue, data.cost, data.thisRank, data.maxRank, data.nextPerks.size());
        }
    }

    PerkData GetPerkData(RE::BGSPerk* perk) {
        auto it = perkDataDatabase.find(perk);

        if (it == perkDataDatabase.end()) {
            logger::error("Perk data not found for perk {:08X}", perk ? perk->formID : 0);
            return {};
        }

        return it->second;
    }
    void PlayerLearnPerk(RE::BGSPerk* perk) {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) return;
        auto& gameState = player->GetGameStatsData();
        std::int8_t playerPerkCount = gameState.perkCount;
        logger::debug("Perk points before learning = {}", playerPerkCount);
        if (playerPerkCount > 0) {
            gameState.perkCount = playerPerkCount - 1;
            player->AddPerk(perk);
            isPendingPerks = false;
            cashedPerks.clear();
            logger::debug("Perk points after learning = {}", gameState.perkCount);
            PRNG::UpdateSeedCheckpoint();
            logger::info("Successfully added {} to the player", perk->GetFullName());
        }
    }
    std::vector<RE::BGSPerk*> GeneratePRandomPerkSelection() {
        if (isPendingPerks == true) {
            return cashedPerks;
        }
        std::vector<RE::BGSPerk*> chosenPerks;
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) return chosenPerks;

        auto availablePerks = GetAvailablePerks(player);
        logger::info("Available perks size {}", availablePerks.size());

        if (availablePerks.size() < PRandPerkCount) {
            logger::warn("Available perks number is less than perk options");
        }

        size_t pool = availablePerks.size();
        int count = std::min(PRandPerkCount, static_cast<int>(pool));
        logger::debug("SEED before {}", PRNG::GetCurrentSeed());

        for (int i = 0; i < count; ++i) {
            size_t prand = PRNG::GeneratePRand(pool);

            auto* prandPerk = availablePerks[prand];
            chosenPerks.push_back(prandPerk);
            logger::debug("PRNG perk #{} is {} seed {}", i, prandPerk->GetFullName(), PRNG::GetCurrentSeed());

            --pool;
            std::swap(availablePerks[prand], availablePerks[pool]);
        }
        logger::debug("SEED after {}", PRNG::GetCurrentSeed());
        cashedPerks = chosenPerks;
        isPendingPerks = true;
        return chosenPerks;
    }
    std::int8_t GetPlayerPerkCount() {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) {
            logger::error("No player singleton");
            return 0;
        }
        auto& gameState = player->GetGameStatsData();
        return gameState.perkCount;
    }
    void OnRevert() {
        isPendingPerks = false;
        cashedPerks.clear();
    }
    bool IsPerkInDatabase(RE::BGSPerk* perk) {
        if (!perk) return false;
        for (const auto& [av, perks] : perkDatabase) {
            if (perks.contains(perk)) {
                return true;
            }
        }
        return false;
    }
}