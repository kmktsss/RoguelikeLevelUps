#include "LearnPerkHook.h"

#include "PerksHandler.h"
#include "TranslationManager.h"
#include "ui_backend/UIHandler.h"

#include <optional>
#include <unordered_set>

namespace
{
    struct Selection
    {
        std::uint32_t tree;
        RE::StatsNode* node;
        const RE::BSTArray<RE::ActorValue>* skillTrees;
    };

    std::optional<Selection> GetSelection(RE::StatsMenu* menu)
    {
        const auto read = [](auto* data) -> std::optional<Selection> {
            if (!data || !data->unk1C8) {
                return std::nullopt;
            }
            return Selection{ data->selectedTree, data->unk1C8, &data->skillTrees };
        };

        if (!menu) {
            return std::nullopt;
        }
        return REL::Module::IsVR() ? read(menu->GetVRRuntimeData()) : read(menu->GetRuntimeData());
    }

    RE::BGSSkillPerkTreeNode* FindNode(
        RE::BGSSkillPerkTreeNode* node,
        std::uint32_t index,
        std::unordered_set<RE::BGSSkillPerkTreeNode*>& visited)
    {
        if (!node || !visited.insert(node).second) {
            return nullptr;
        }
        if (node->index == index) {
            return node;
        }
        for (auto* child : node->children) {
            if (auto* found = FindNode(child, index, visited)) {
                return found;
            }
        }
        return nullptr;
    }

    
    RE::BGSPerk* GetSelectedPerk(RE::StatsMenu* menu)
    {
        // no best forms perks
        const auto* controls = RE::MenuControls::GetSingleton();
        if (controls && controls->InBeastForm()) {
            return nullptr;
        }

        const auto selection = GetSelection(menu);
        if (!selection || selection->tree >= selection->skillTrees->size()) {
            return nullptr;
        }

        auto* info = RE::ActorValueList::GetActorValueInfo((*selection->skillTrees)[selection->tree]);
        if (!info) {
            return nullptr;
        }

        std::unordered_set<RE::BGSSkillPerkTreeNode*> visited;
        const auto index = static_cast<std::uint32_t>(selection->node->unk48);
        auto* node = FindNode(info->perkTree, index, visited);

        auto* perk = node ? node->perk : nullptr;
        auto* player = RE::PlayerCharacter::GetSingleton();
        while (perk && player->HasPerk(perk)) {
            perk = perk->nextPerk;
        }
        return perk;
    }
}

void LearnPerkHook::Hook()
{
    uintptr_t address = REL::VariantID(51715, 52592, 0x8F8520).address();
    uintptr_t offset = REL::VariantOffset(0x36, 0x36, 0x42).offset();
    _LearnPerk = SKSE::GetTrampoline().write_call<5>(address + offset, LearnPerk);
}

void LearnPerkHook::LearnPerk(RE::StatsMenu* menu)
{
    auto* perk = GetSelectedPerk(menu);
    if (perk && PerksHandler::IsPerkInDatabase(perk)) {
        ShowLearnPerkMessageBox();
        return;
    }

    std::int8_t playerPerkCountBefore = PerksHandler::GetPlayerPerkCount();
    _LearnPerk(menu);
    std::int8_t playerPerkCountCurrent = PerksHandler::GetPlayerPerkCount();

    if (playerPerkCountBefore != playerPerkCountCurrent) {
        // clear cached stuff
        UIHandler::OnRevert();
        // open again if needed if it is 0 it will not open
        UIHandler::OnStatsMenuClosed();
    }
}

void LearnPerkHook::ShowLearnPerkMessageBox()
{
    auto* vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
    if (!vm) {
        return;
    }
    static constexpr auto kDefaultText = "Close skills menu to learn the perks";

    const auto& translation = TranslationManager::GetTranslation();
    std::string message = kDefaultText;

    if (translation.contains("closeToLearnMessage")) {
        message = translation["closeToLearnMessage"].get<std::string>();
    } else {
        logger::warn("TranslationManager: missing key 'closeToLearnMessage', using default text");
    }

    RE::BSTSmartPointer<RE::BSScript::IStackCallbackFunctor> result;
    RE::BSFixedString text(message);

    auto args = RE::MakeFunctionArguments(std::move(text));

    vm->DispatchStaticCall("Debug", "MessageBox", args, result);
}