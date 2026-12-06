add_library(valenne_core STATIC
    Core/Engine.cpp
    Rendering/SoftwareRenderer.cpp
    World/CityBlock.cpp
)

target_include_directories(valenne_core PUBLIC ${PROJECT_SOURCE_DIR})
if(MSVC)
    target_compile_options(valenne_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(valenne_core PRIVATE -Wall -Wextra -Wpedantic)
endif()
