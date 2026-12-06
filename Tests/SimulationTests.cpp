#include "Engine/World/World.hpp"
#include "Game/Simulation/WorldClock.hpp"

#include <cassert>

int main() {
    Valenne::WorldClock clock;
    assert(clock.hour() == 8);
    assert(!clock.isNight());

    clock.update(150.0); // 150 real seconds advance one in-game hour.
    assert(clock.hour() == 9);
    clock.update(-30.0); // Invalid elapsed time is ignored.
    assert(clock.hour() == 9);

    clock.gameSeconds = 23.0 * 3600.0;
    assert(clock.isNight());
    clock.update(3600.0);
    assert(clock.hour() == 23); // One real hour is one complete in-game day.

    const Valenne::District* district = Valenne::findDistrict({0.0f,20.0f});
    assert(district != nullptr);
    assert(district->name == "Downtown");
    return 0;
}
