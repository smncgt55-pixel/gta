#include "Game/Vehicles/Vehicle.hpp"

#include <cmath>
#include <cassert>

int main() {
    Valenne::Vehicle car{42, 10.0f, -5.0f, 0.0f, 0.0f, 32.0f, 100.0f, Valenne::VehicleState::Parked};
    assert(!Valenne::enterVehicle(car) == false); // usable vehicle
    assert(Valenne::enterVehicle(car));
    assert(car.state == Valenne::VehicleState::Entered);

    Valenne::updateVehicle(car, 1.0f, 0.0f, 1.0f);
    assert(car.speed > 0.0f);
    assert(car.positionZ > -5.0f);

    Valenne::damageVehicle(car, 25.0f);
    assert(car.health == 75.0f);
    assert(Valenne::exitVehicle(car));
    assert(car.state == Valenne::VehicleState::Parked);

    Valenne::damageVehicle(car, 75.0f);
    assert(car.state == Valenne::VehicleState::Wrecked);
    assert(!Valenne::enterVehicle(car));
    return 0;
}
