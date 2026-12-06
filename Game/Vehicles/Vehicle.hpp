#pragma once

#include <array>
#include <cstdint>

namespace Valenne {

enum class VehicleState : std::uint8_t { Parked, Entered, Moving, Wrecked };

struct Vehicle {
    std::uint32_t id = 0;
    float positionX = 0.0f;
    float positionZ = 0.0f;
    float heading = 0.0f;
    float speed = 0.0f;
    float maxSpeed = 32.0f;
    float health = 100.0f;
    VehicleState state = VehicleState::Parked;
};

inline bool enterVehicle(Vehicle& vehicle) {
    if (vehicle.state == VehicleState::Parked && vehicle.health > 0.0f) {
        vehicle.state = VehicleState::Entered;
        return true;
    }
    return false;
}

inline bool exitVehicle(Vehicle& vehicle) {
    if (vehicle.state == VehicleState::Entered || vehicle.state == VehicleState::Moving) {
        vehicle.speed = 0.0f;
        vehicle.state = VehicleState::Parked;
        return true;
    }
    return false;
}

inline void updateVehicle(Vehicle& vehicle, float throttle, float steering, float deltaSeconds) {
    if (vehicle.state == VehicleState::Wrecked || vehicle.health <= 0.0f) {
        vehicle.speed = 0.0f;
        vehicle.state = VehicleState::Wrecked;
        return;
    }
    throttle = throttle > 1.0f ? 1.0f : (throttle < -1.0f ? -1.0f : throttle);
    steering = steering > 1.0f ? 1.0f : (steering < -1.0f ? -1.0f : steering);
    if (deltaSeconds <= 0.0f) return;

    vehicle.speed += throttle * 12.0f * deltaSeconds;
    if (vehicle.speed > vehicle.maxSpeed) vehicle.speed = vehicle.maxSpeed;
    if (vehicle.speed < -vehicle.maxSpeed * 0.35f) vehicle.speed = -vehicle.maxSpeed * 0.35f;
    if (throttle == 0.0f) vehicle.speed *= 0.95f;

    vehicle.heading += steering * 1.5f * deltaSeconds * (vehicle.speed >= 0.0f ? 1.0f : -1.0f);
    vehicle.positionX += std::sin(vehicle.heading) * vehicle.speed * deltaSeconds;
    vehicle.positionZ += std::cos(vehicle.heading) * vehicle.speed * deltaSeconds;
    vehicle.state = std::abs(vehicle.speed) > 0.1f ? VehicleState::Moving : VehicleState::Entered;
}

inline void damageVehicle(Vehicle& vehicle, float amount) {
    if (amount <= 0.0f) return;
    vehicle.health -= amount;
    if (vehicle.health <= 0.0f) {
        vehicle.health = 0.0f;
        vehicle.speed = 0.0f;
        vehicle.state = VehicleState::Wrecked;
    }
}

} // namespace Valenne
