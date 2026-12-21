#pragma once
#include "Serialization.h"
#include "PRNG.h"
#include "./ui_backend/UIHandler.h"
#include "PerksHandler.h"

namespace Serialization {
    namespace {
        constexpr auto PluginID = static_cast<std::uint32_t>('RLU0');
        constexpr auto RecordPRNG = static_cast<std::uint32_t>('PRNG');
        constexpr std::uint32_t RecordVersion = 1;

        void OnSave(SKSE::SerializationInterface* a_intfc) {
            logger::info("Serialization OnSave");
            if (a_intfc->OpenRecord(RecordPRNG, RecordVersion)) {
                std::string state = PRNG::SaveSeedCheckpoint();
                std::uint32_t len = static_cast<std::uint32_t>(state.size());
                a_intfc->WriteRecordData(&len, sizeof(len));
                a_intfc->WriteRecordData(state.data(), len);
                logger::info("Serialization: saved PRNG state {} ({} bytes)", state, len);
            }
        }

        void OnLoad(SKSE::SerializationInterface* a_intfc) {
            logger::info("Serialization OnLoad");

            std::uint32_t type, version, length;
            while (a_intfc->GetNextRecordInfo(type, version, length)) {

                if (type != RecordPRNG) {
                    logger::warn("Serialization: unknown record type {:X}", type);
                    continue;
                }

                std::uint32_t len = 0;
                if (!a_intfc->ReadRecordData(&len, sizeof(len))) {
                    logger::error("Serialization: failed to read length");
                    continue;
                }

                // protects broken saves
                if (len == 0 || len > 32) {
                    logger::error("Serialization: invalid PRNG state size {}", len);
                    PRNG::GenerateSeed();
                    continue;
                }

                std::string state(len, '\0');
                if (!a_intfc->ReadRecordData(state.data(), len)) {
                    logger::error("Serialization: failed to read PRNG state");
                    PRNG::GenerateSeed();
                    continue;
                }

                PRNG::LoadSeed(state);
                UIHandler::OnLoad();

            }
        }

        void OnRevert(SKSE::SerializationInterface*) {
            logger::info("Serialization OnRevert");
            PRNG::GenerateSeed();
            PerksHandler::OnRevert();
            UIHandler::OnRevert();
            logger::info("Serialization: reverted all state");

        }
    }

    void Register() {
        auto* serialization = SKSE::GetSerializationInterface();
        serialization->SetUniqueID(PluginID);
        serialization->SetSaveCallback(OnSave);
        serialization->SetLoadCallback(OnLoad);
        serialization->SetRevertCallback(OnRevert);
        logger::info("Serialization: registered");
    }
}