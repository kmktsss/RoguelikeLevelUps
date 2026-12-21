#include "prng.h"

#include <limits>
#include <random>
#include <sstream>

namespace PRNG {
    namespace {
        uint32_t state = 1;
        uint32_t state_checkpoint = 1;

        uint32_t xorshift32() {
            state ^= state << 13;
            state ^= state >> 17;
            state ^= state << 5;
            return state;
        }
    }

    void GenerateSeed() {
        std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<uint32_t> dist(1, UINT32_MAX);
        state = dist(rng);
        state_checkpoint = state;
        logger::info("PRNG: new seed generated: {}", state);
    }
    uint32_t GetCurrentSeed(){
        return state;
    }

    std::string SaveSeedCheckpoint() { 
        return std::to_string(state_checkpoint); 
    }
    void UpdateSeedCheckpoint(){
        state_checkpoint = state;
        logger::debug("Updated seed checkpoint = {}", state_checkpoint);
    }
    void LoadSeed(const std::string& savedState) {
        if (savedState.empty()) {
            logger::warn("PRNG: no saved state, generating new seed");
            GenerateSeed();
            return;
        }

        std::istringstream iss(savedState);
        uint32_t loaded;

        iss >> loaded;
        if (iss.fail() || loaded == 0) {
            logger::error("PRNG: corrupted state, generating new seed");
            GenerateSeed();
        } else {
            state = loaded;
            state_checkpoint = loaded;
            logger::info("PRNG: state restored: {}", state);
        }
    }

    size_t GeneratePRand(size_t length) {
        if (length == 0) {
            logger::warn("PRNG: length == 0, returning 0");
            return 0;
        }

        uint32_t r = xorshift32();
        return r % length;
    }
}