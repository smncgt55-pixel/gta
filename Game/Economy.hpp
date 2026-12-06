#pragma once

#include <string>

namespace Valenne {

struct PlayerProfile {
    std::string name = "Joueur";
    float money = 25.0f;
    int energy = 100;
    int health = 100;
};

inline void pay(PlayerProfile& player, float amount) {
    if (amount >= 0.0f && player.money >= amount) player.money -= amount;
}

inline void addMoney(PlayerProfile& player, float amount) {
    if (amount >= 0.0f) player.money += amount;
}

} // namespace Valenne
