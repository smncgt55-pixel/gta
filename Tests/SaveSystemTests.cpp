#include "Game/Save/SaveSystem.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>

int main() {
    const std::string path = "valenne_save_test.dat";
    Valenne::SaveGameData original;
    original.playerName = "Camille Moreau";
    original.districtId = "beachfront";
    original.money = 123.5f;
    original.health = 87;
    original.energy = 61;
    original.positionX = -42.25f;
    original.positionY = 1.0f;
    original.positionZ = 19.75f;
    original.gameSeconds = 32123.5;
    assert(Valenne::saveGame(path, original));

    Valenne::SaveGameData loaded;
    assert(Valenne::loadGame(path, loaded));
    assert(loaded.playerName == original.playerName);
    assert(loaded.districtId == original.districtId);
    assert(std::abs(loaded.money - original.money) < 0.001f);
    assert(loaded.health == original.health && loaded.energy == original.energy);
    assert(std::abs(loaded.positionX - original.positionX) < 0.001f);
    assert(std::abs(loaded.positionZ - original.positionZ) < 0.001f);
    assert(std::abs(loaded.gameSeconds - original.gameSeconds) < 0.001);

    auto invalid = original;
    invalid.money = -1.0f;
    assert(!Valenne::saveGame(path, invalid));

    { std::ofstream corrupt(path, std::ios::trunc); corrupt << "bad save"; }
    assert(!Valenne::loadGame(path, loaded));
    std::filesystem::remove(path);
    return 0;
}
