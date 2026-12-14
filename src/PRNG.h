#pragma once
#include <string>
#include <cstdint>

namespace PRNG {
    void GenerateSeed();
    std::string SaveSeed();
    void LoadSeed(const std::string& state);
    size_t GeneratePRand(size_t length);
    void UpdateSeedCheckpoint();
}