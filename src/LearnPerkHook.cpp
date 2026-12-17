#include "LearnPerkHook.h"
#include "TranslationManager.h"

void LearnPerkHook::Hook()
{
    uintptr_t address = REL::VariantID(51648, 52521, 0x8EE6D0).address();
    _LearnPerk = SKSE::GetTrampoline().write_branch<5>(address, LearnPerk);
}

void LearnPerkHook::LearnPerk(RE::StatsMenu* a1)
{
    ShowLearnPerkMessageBox();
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

    vm->DispatchStaticCall(
        "Debug",
        "MessageBox",
        args,
        result
    );
}