#pragma once

#include <array>
#include <cstdint>
#include <string>

namespace Valenne {

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

struct District {
    std::string id;
    std::string name;
    float areaKm2 = 0.0f;
    float north = 0.0f;
    float south = 0.0f;
    float east = 0.0f;
    float west = 0.0f;
};

inline constexpr std::array<District,15> Districts = {{
    {"downtown","Downtown",5.0f,40.0f,0.0f,40.0f,-40.0f},
    {"financial","Financial District",2.0f,40.0f,0.0f,20.0f,-20.0f},
    {"north_residential","North Residential",7.0f,70.0f,40.0f,50.0f,-50.0f},
    {"south_residential","South Residential",6.0f,0.0f,-30.0f,50.0f,-50.0f},
    {"hillside","Hillside",6.0f,100.0f,60.0f,100.0f,20.0f},
    {"commercial","Commercial District",5.0f,20.0f,-20.0f,100.0f,20.0f},
    {"cultural","Cultural District",3.0f,40.0f,0.0f,-20.0f,-60.0f},
    {"university","University District",4.0f,60.0f,20.0f,-40.0f,-80.0f},
    {"industrial","Industrial District",6.0f,20.0f,-30.0f,100.0f,40.0f},
    {"port","Port Valenne",4.0f,-30.0f,-70.0f,50.0f,-10.0f},
    {"marina","Marina District",2.0f,-30.0f,-70.0f,-10.0f,-50.0f},
    {"beachfront","Beachfront",4.0f,-30.0f,-70.0f,-50.0f,-100.0f},
    {"airport","Airport District",7.0f,30.0f,-40.0f,100.0f,55.0f},
    {"north_park","North Park",3.0f,100.0f,60.0f,20.0f,-20.0f},
    {"sports","Sports District",3.0f,-20.0f,-60.0f,40.0f,0.0f}
}};

inline bool isInsideDistrict(const District& district, float x, float z) {
    return x >= district.west && x <= district.east && z >= district.south && z <= district.north;
}

} // namespace Valenne
