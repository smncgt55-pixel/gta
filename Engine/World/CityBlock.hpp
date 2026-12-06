#pragma once

#include "Engine/Math/Vec3.hpp"
#include "Engine/Rendering/SoftwareRenderer.hpp"

#include <vector>

namespace Valenne {

struct Box {
    Vec3 center;
    Vec3 size;
    Color color;
};

class CityBlock {
public:
    CityBlock();
    void addBox(const Box& box);
    void render(SoftwareRenderer& renderer, const Vec3& cameraPosition,
                const Vec3& cameraTarget) const;
    [[nodiscard]] const std::vector<Box>& objects() const noexcept { return objects_; }

private:
    std::vector<Box> objects_;
};

} // namespace Valenne
