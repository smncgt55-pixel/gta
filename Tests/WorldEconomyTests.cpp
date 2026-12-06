#include "Game/Economy.hpp"
#include "Game/Missions.hpp"
#include "Engine/World/Districts.hpp"
#include <cassert>

int main() {
    Valenne::PlayerProfile player;
    assert(player.money == 25.0f);
    Valenne::pay(player,7.0f);
    assert(player.money == 18.0f);
    Valenne::addMoney(player,65.0f);
    assert(player.money == 83.0f);

    assert(Valenne::Districts.size() == 15);
    assert(Valenne::Districts[0].name == "Downtown");
    assert(Valenne::initialMissions[0].state == Valenne::MissionState::Active);

    const Valenne::District downtown = Valenne::Districts[0];
    assert(Valenne::isInsideDistrict(downtown,0.0f,20.0f));
    return 0;
}
