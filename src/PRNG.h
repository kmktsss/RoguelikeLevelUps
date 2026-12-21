#pragma once
#include <string>
#include <cstdint>

namespace PRNG {
    void GenerateSeed();
    std::string SaveSeedCheckpoint();
    void LoadSeed(const std::string& state);
    size_t GeneratePRand(size_t length);
    void UpdateSeedCheckpoint();
    uint32_t GetCurrentSeed();
}