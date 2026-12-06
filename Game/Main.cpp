#include "Engine/Core/Engine.hpp"
#include "Engine/Rendering/SoftwareRenderer.hpp"
#include "Engine/World/CityBlock.hpp"
#include "Engine/World/World.hpp"
#include "Game/Save/SaveSystem.hpp"
#include "Game/Simulation/WorldClock.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>

int main() {
    Valenne::Engine engine;
    if (!engine.initialize()) return 1;
    Valenne::SoftwareRenderer renderer(960,540);
    const Valenne::CityBlock street;
    Valenne::Vec3 player{0.0f,0.0f,0.0f};
    Valenne::WorldClock clock;
    constexpr const char* savePath = "valenne_save.dat";

    Valenne::SaveGameData saved;
    if (Valenne::loadGame(savePath, saved)) {
        player = {saved.positionX, saved.positionY, saved.positionZ};
        clock.gameSeconds = saved.gameSeconds;
        std::cout << "Sauvegarde chargee pour " << saved.playerName << ".\n";
    }

    std::cout << "VALENNE | WASD explorer, save sauvegarder, load charger, q quitter.\n";
    std::string input;
    bool firstFrame = true;
    auto previousTick = std::chrono::steady_clock::now();
    while (firstFrame || (std::cout << "> " && std::getline(std::cin,input) && input!="q")) {
        firstFrame = false;
        const auto now = std::chrono::steady_clock::now();
        clock.update(std::chrono::duration<double>(now - previousTick).count());
        previousTick = now;

        if (input == "save") {
            Valenne::SaveGameData data;
            data.playerName = saved.playerName;
            data.money = saved.money;
            data.health = saved.health;
            data.energy = saved.energy;
            data.positionX = player.x;
            data.positionY = player.y;
            data.positionZ = player.z;
            data.gameSeconds = clock.gameSeconds;
            if (const auto* district = Valenne::findDistrict({player.x, player.z}))
                data.districtId = district->id;
            if (Valenne::saveGame(savePath, data)) {
                saved = data;
                std::cout << "Partie sauvegardee dans " << savePath << ".\n";
            } else {
                std::cerr << "Echec de la sauvegarde.\n";
            }
            input.clear();
            continue;
        }
        if (input == "load") {
            if (Valenne::loadGame(savePath, saved)) {
                player = {saved.positionX, saved.positionY, saved.positionZ};
                clock.gameSeconds = saved.gameSeconds;
                std::cout << "Partie chargee.\n";
            } else {
                std::cerr << "Aucune sauvegarde valide a charger.\n";
            }
            input.clear();
            continue;
        }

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
                  << ") | " << clock.hour() << ':' << (clock.minute() < 10 ? "0" : "")
                  << clock.minute() << " | image rendue: valenne_frame.ppm\n";
        input.clear();
    }
    engine.shutdown();
    return 0;
}
