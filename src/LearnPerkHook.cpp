#include "LearnPerkHook.h"

#include "PerksHandler.h"
#include "TranslationManager.h"
#include "ui_backend/UIHandler.h"
#include <unordered_set>
namespace
{
    struct Selection
    {
        std::uint32_t tree;
        RE::StatsNode* node;
    };
    std::optional<Selection> GetSelection(RE::StatsMenu* menu)
    {
        const auto read = [](auto* data) -> std::optional<Selection> {
            if (!data || !data->unk1C8) {
                return std::nullopt;
            }
            return Selection{ data->selectedTree, data->unk1C8 };
        };
 
        if (!menu) {
            return std::nullopt;
        }
        return REL::Module::IsVR() ? read(menu->GetVRRuntimeData()) : read(menu->GetRuntimeData());
    }
}
void LearnPerkHook::Hook() {
    uintptr_t address = REL::VariantID(51715, 52592, 0x8F8520).address();
    uintptr_t offset = REL::VariantOffset(0x36, 0x36, 0x42).offset();
    _LearnPerk = SKSE::GetTrampoline().write_call<5>(address + offset, LearnPerk);
}
void LearnPerkHook::LearnPerk(RE::StatsMenu* menu) {
    const auto selection = GetSelection(menu);
    const auto selectedTree = selection->tree;
    //vanilla tree;
    if(selectedTree >= 0 && selectedTree <= 17){
        logger::info("Vanilla tree perk, tree index {}",selectedTree);
        ShowLearnPerkMessageBox();
    }else{ // not vanilla tree
        std::int8_t playerPerkCountBefore = PerksHandler::GetPlayerPerkCount();
        _LearnPerk(menu);
        std::int8_t playerPerkCountCurrent = PerksHandler::GetPlayerPerkCount();
        // if changed
        if(playerPerkCountBefore != playerPerkCountCurrent){
            // clear cached stuff
            UIHandler::OnRevert();
            // open again if needed if it is 0 it will not open
            UIHandler::OnStatsMenuClosed();
        }
    }
    
}

void LearnPerkHook::ShowLearnPerkMessageBox() {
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