#include "LearnPerkHook.h"

#include "PerksHandler.h"
#include "TranslationManager.h"
#include "ui_backend/UIHandler.h"
#include <unordered_set>

void LearnPerkHook::Hook() {
    uintptr_t address = REL::VariantID(51715, 52592, 0x8F8520).address();
    uintptr_t offset = REL::VariantOffset(0x36, 0x36, 0x42).offset();
    _LearnPerk = SKSE::GetTrampoline().write_call<5>(address + offset, LearnPerk);
}
void LearnPerkHook::LearnPerk(RE::StatsMenu* menu) {
    auto* data = menu ? menu->GetRuntimeData() : nullptr;
    if (!data || !data->unk1C8) {
        return;
    }
    //vanilla tree;
    if(data->selectedTree >= 0 && data->selectedTree <= 17){
        logger::info("Vanilla tree perk, tree index {}",data->selectedTree);
        // ShowLearnPerkMessageBox();
    }else{ // not vanilla tree
    }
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