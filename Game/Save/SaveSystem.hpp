#pragma once

#include <string>

namespace Valenne {

struct SaveGameData {
    std::string playerName = "Joueur";
    std::string districtId = "downtown";
    float money = 25.0f;
    int health = 100;
    int energy = 100;
    float positionX = 0.0f;
    float positionY = 0.0f;
    float positionZ = 0.0f;
    double gameSeconds = 8.0 * 60.0 * 60.0;
};

// Versioned, plain-text local save format. Loading rejects malformed or unsafe values.
bool saveGame(const std::string& path, const SaveGameData& data);
bool loadGame(const std::string& path, SaveGameData& data);

} // namespace Valenne
