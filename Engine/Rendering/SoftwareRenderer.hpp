#pragma once

#include "Engine/Math/Vec3.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace Valenne {

struct Color {
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;
};

struct Triangle3 {
    Vec3 a;
    Vec3 b;
    Vec3 c;
    Color color;
};

class SoftwareRenderer {
public:
    SoftwareRenderer(int width, int height);
    void clear(Color color);
    void drawTriangle(const Triangle3& triangle, const Vec3& cameraPosition,
                      const Vec3& cameraTarget, float verticalFovDegrees = 70.0f);
    bool savePpm(const std::string& path) const;
    [[nodiscard]] int width() const noexcept { return width_; }
    [[nodiscard]] int height() const noexcept { return height_; }

private:
    struct ProjectedVertex { float x; float y; float depth; };
    bool project(const Vec3& point, const Vec3& cameraPosition, const Vec3& cameraTarget,
                 float focalLength, ProjectedVertex& output) const;
    void putPixel(int x, int y, float depth, Color color);

    int width_;
    int height_;
    std::vector<Color> pixels_;
    std::vector<float> depth_;
};

} // namespace Valenne
