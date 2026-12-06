#include "Engine/Rendering/SoftwareRenderer.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>

namespace Valenne {
namespace {
float edge(float ax, float ay, float bx, float by, float px, float py) {
    return (px-ax)*(by-ay) - (py-ay)*(bx-ax);
}
}

SoftwareRenderer::SoftwareRenderer(int width, int height)
    : width_(std::max(width, 1)), height_(std::max(height, 1)),
      pixels_(static_cast<std::size_t>(width_ * height_)),
      depth_(static_cast<std::size_t>(width_ * height_)) {}

void SoftwareRenderer::clear(Color color) {
    std::fill(pixels_.begin(), pixels_.end(), color);
    std::fill(depth_.begin(), depth_.end(), INFINITY);
}

bool SoftwareRenderer::project(const Vec3& point, const Vec3& cameraPosition,
                               const Vec3& cameraTarget, float focalLength,
                               ProjectedVertex& output) const {
    const Vec3 forward = normalized(cameraTarget - cameraPosition);
    const Vec3 right = normalized(cross(forward, Vec3{0.0f, 1.0f, 0.0f}));
    const Vec3 up = normalized(cross(right, forward));
    const Vec3 relative = point - cameraPosition;
    const float z = dot(relative, forward);
    if (z <= 0.05f) return false;
    const float aspect = static_cast<float>(width_) / static_cast<float>(height_);
    output.x = static_cast<float>(width_) * 0.5f + dot(relative, right) * focalLength / z;
    output.y = static_cast<float>(height_) * 0.5f - dot(relative, up) * focalLength * aspect / z;
    output.depth = z;
    return true;
}

void SoftwareRenderer::putPixel(int x, int y, float depth, Color color) {
    if (x < 0 || y < 0 || x >= width_ || y >= height_) return;
    const auto index = static_cast<std::size_t>(y * width_ + x);
    if (depth < depth_[index]) {
        depth_[index] = depth;
        pixels_[index] = color;
    }
}

void SoftwareRenderer::drawTriangle(const Triangle3& triangle, const Vec3& cameraPosition,
                                    const Vec3& cameraTarget, float verticalFovDegrees) {
    const float radians = verticalFovDegrees * 0.017453292519943295f;
    const float focal = static_cast<float>(height_) / (2.0f * std::tan(radians * 0.5f));
    ProjectedVertex a{}, b{}, c{};
    if (!project(triangle.a, cameraPosition, cameraTarget, focal, a) ||
        !project(triangle.b, cameraPosition, cameraTarget, focal, b) ||
        !project(triangle.c, cameraPosition, cameraTarget, focal, c)) return;

    const int minX = std::max(0, static_cast<int>(std::floor(std::min({a.x,b.x,c.x}))));
    const int maxX = std::min(width_-1, static_cast<int>(std::ceil(std::max({a.x,b.x,c.x}))));
    const int minY = std::max(0, static_cast<int>(std::floor(std::min({a.y,b.y,c.y}))));
    const int maxY = std::min(height_-1, static_cast<int>(std::ceil(std::max({a.y,b.y,c.y}))));
    const float area = edge(a.x,a.y,b.x,b.y,c.x,c.y);
    if (std::abs(area) < 1.0e-5f) return;

    for (int y=minY; y<=maxY; ++y) {
        for (int x=minX; x<=maxX; ++x) {
            const float px=static_cast<float>(x)+0.5f, py=static_cast<float>(y)+0.5f;
            const float wa=edge(b.x,b.y,c.x,c.y,px,py)/area;
            const float wb=edge(c.x,c.y,a.x,a.y,px,py)/area;
            const float wc=1.0f-wa-wb;
            if (wa>=0.0f && wb>=0.0f && wc>=0.0f)
                putPixel(x,y,wa*a.depth+wb*b.depth+wc*c.depth,triangle.color);
        }
    }
}

bool SoftwareRenderer::savePpm(const std::string& path) const {
    std::ofstream output(path, std::ios::binary);
    if (!output) return false;
    output << "P6\n" << width_ << ' ' << height_ << "\n255\n";
    for (const Color color : pixels_) {
        const char rgb[] = {static_cast<char>(color.r), static_cast<char>(color.g), static_cast<char>(color.b)};
        output.write(rgb, sizeof(rgb));
    }
    return output.good();
}

} // namespace Valenne
