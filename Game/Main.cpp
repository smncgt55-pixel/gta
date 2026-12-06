#include "Engine/Core/Engine.hpp"
#include "Engine/Rendering/SoftwareRenderer.hpp"
#include "Engine/World/CityBlock.hpp"

#include <iostream>
#include <string>

int main() {
    Valenne::Engine engine;
    if (!engine.initialize()) return 1;
    Valenne::SoftwareRenderer renderer(960,540);
    const Valenne::CityBlock street;
    Valenne::Vec3 player{0.0f,0.0f,0.0f};

    std::cout << "VALENNE | WASD pour explorer, q pour quitter.\n";
    std::string input;
    bool firstFrame=true;
    while (firstFrame || (std::cout << "> " && std::getline(std::cin,input) && input!="q")) {
        firstFrame=false;
        for (const char key : input) {
            if (key=='w' || key=='W') player.z+=2.0f;
            if (key=='s' || key=='S') player.z-=2.0f;
            if (key=='a' || key=='A') player.x-=2.0f;
            if (key=='d' || key=='D') player.x+=2.0f;
        }
        player.x=std::clamp(player.x,-3.0f,3.0f);
        player.z=std::clamp(player.z,-5.0f,90.0f);
        renderer.clear({135,177,204});
        const Valenne::Vec3 camera{player.x,2.1f,player.z-8.0f};
        const Valenne::Vec3 target{player.x,1.2f,player.z+8.0f};
        street.render(renderer,camera,target);
        if (!renderer.savePpm("valenne_frame.ppm")) {
            std::cerr << "Impossible d'ecrire valenne_frame.ppm\n";
            engine.shutdown();
            return 2;
        }
        std::cout << "Position: (" << player.x << ", " << player.z
                  << ") | image rendue: valenne_frame.ppm\n";
        input.clear();
    }
    engine.shutdown();
    return 0;
}
