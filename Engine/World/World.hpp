#pragma once

#include "Engine/World/Districts.hpp"

namespace Valenne {

struct WorldCoordinate {
    float x = 0.0f;
    float z = 0.0f;
};

inline const District* findDistrict(WorldCoordinate position) {
    for (const District& district : Districts) {
        if (isInsideDistrict(district, position.x, position.z)) return &district;
    }
    return nullptr;
}

} // namespace Valenne
