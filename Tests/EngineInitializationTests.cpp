#include "Engine/Core/Engine.hpp"
#include "Engine/Rendering/SoftwareRenderer.hpp"
#include "Engine/World/CityBlock.hpp"

#include <cassert>
#include <filesystem>

int main() {
    Valenne::Engine engine;
    assert(engine.initialize());
    assert(engine.isRunning());

    Valenne::SoftwareRenderer renderer(64,48);
    renderer.clear({10,20,30});
    Valenne::CityBlock block;
    assert(!block.objects().empty());
    block.render(renderer,{0,2,-8},{0,1,8});
    assert(renderer.savePpm("valenne_test_frame.ppm"));
    assert(std::filesystem::file_size("valenne_test_frame.ppm") > 64u*48u*3u);

    engine.shutdown();
    assert(!engine.isRunning());
    std::filesystem::remove("valenne_test_frame.ppm");
    return 0;
}
