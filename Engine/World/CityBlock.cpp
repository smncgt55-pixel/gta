#include "Engine/World/CityBlock.hpp"

#include <array>

namespace Valenne {
namespace {
constexpr Color asphalt{56,59,61};
constexpr Color sidewalk{146,145,141};

void emitBox(const Box& box, SoftwareRenderer& renderer, const Vec3& camera, const Vec3& target) {
    const Vec3 h=box.size*0.5f;
    const std::array<Vec3,8> v{{
        {box.center.x-h.x,box.center.y-h.y,box.center.z-h.z},
        {box.center.x+h.x,box.center.y-h.y,box.center.z-h.z},
        {box.center.x+h.x,box.center.y+h.y,box.center.z-h.z},
        {box.center.x-h.x,box.center.y+h.y,box.center.z-h.z},
        {box.center.x-h.x,box.center.y-h.y,box.center.z+h.z},
        {box.center.x+h.x,box.center.y-h.y,box.center.z+h.z},
        {box.center.x+h.x,box.center.y+h.y,box.center.z+h.z},
        {box.center.x-h.x,box.center.y+h.y,box.center.z+h.z}
    }};
    constexpr int faces[12][3]={{0,2,1},{0,3,2},{4,5,6},{4,6,7},{0,1,5},{0,5,4},
                                {3,7,6},{3,6,2},{0,4,7},{0,7,3},{1,2,6},{1,6,5}};
    for (const auto& face : faces)
        renderer.drawTriangle({v[face[0]],v[face[1]],v[face[2]],box.color},camera,target);
}
}

CityBlock::CityBlock() {
    // Initial playable-scale street: two sidewalks, carriageway, street furniture and buildings.
    addBox({{0,-0.25f,40},{24,0.5f,100},{75,111,81}});
    addBox({{0,0.01f,40},{7.2f,0.04f,100},asphalt});
    addBox({{-5.0f,0.10f,40},{2.5f,0.20f,100},sidewalk});
    addBox({{5.0f,0.10f,40},{2.5f,0.20f,100},sidewalk});
    for (int i=0;i<12;++i) {
        const float z=8.0f+static_cast<float>(i)*7.0f;
        const float height=8.0f+static_cast<float>((i*7)%17);
        const Color facade=(i%2==0)?Color{200,193,177}:Color{126,151,164};
        addBox({{-9.0f,height*0.5f,z},{5.5f,height,5.5f},facade});
        addBox({{9.0f,(height+5.0f)*0.5f,z+3.0f},{5.5f,height+5.0f,5.5f},
                (i%2==0)?Color{183,177,163}:Color{138,155,162}});
    }
    for (int i=0;i<10;++i) {
        const float z=5.0f+static_cast<float>(i)*9.0f;
        addBox({{-4.0f,3.5f,z},{0.12f,7.0f,0.12f},{48,51,54}});
        addBox({{4.0f,3.5f,z+4.0f},{0.12f,7.0f,0.12f},{48,51,54}});
    }
}

void CityBlock::addBox(const Box& box) { objects_.push_back(box); }

void CityBlock::render(SoftwareRenderer& renderer, const Vec3& cameraPosition,
                       const Vec3& cameraTarget) const {
    for (const Box& object : objects_) emitBox(object,renderer,cameraPosition,cameraTarget);
}

} // namespace Valenne
