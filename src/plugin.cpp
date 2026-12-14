#include <spdlog/sinks/basic_file_sink.h>
#include <format>
#include <unordered_set>
#include "Logger.h"
#include "PerksHandler.h"
#include "Serialization.h"
#include "PRNG.h"
#include "SettingsLoader.h"
#include "InputHandler.h"
#include "MenuHandler.h"
#include "PrismaUIHandler.h"
#include "LearnPerkHook.h"
#include "TranslationManager.h"

RE::PlayerCharacter* player = nullptr;

void OnSKSEMessage(SKSE::MessagingInterface::Message* msg) {
    if (msg->type == SKSE::MessagingInterface::kDataLoaded) {
        logger::info("kDataLoaded");
        player = RE::PlayerCharacter::GetSingleton();
        PerksHandler::ProcessPerks();
        PrismaUIHandler::InitPerkSelectionView();

    } else if (msg->type == SKSE::MessagingInterface::kPostLoadGame) {
        logger::info("kPostLoadGame");
    } else if (msg->type == SKSE::MessagingInterface::kInputLoaded){
        logger::info("kInputLoaded");
        InputHandler::Register();
        MenuHandler::Register();
    } else if (msg->type == SKSE::MessagingInterface::kPostPostLoad){
       logger::info("kPostPostLoad");
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* skse) {
    SKSE::Init(skse);

    SetupLog();

    SettingsLoader::Load();
    TranslationManager::Init();

    Serialization::Register();

    PRNG::GenerateSeed();
    
    auto& trampoline = SKSE::GetTrampoline();
    trampoline.create(1024);

    SKSE::GetMessagingInterface()->RegisterListener(OnSKSEMessage);

    LearnPerkHook::Hook();
    return true;
}