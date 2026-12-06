#include "Core/Engine.hpp"

#include <iostream>

namespace Valenne {

Engine::Engine() = default;
Engine::~Engine() = default;

bool Engine::initialize() {
    running_ = true;
    std::cout << "VALENNE Engine initialized\n";
    return true;
}

void Engine::run() {
    while (running_) {
        std::cout << "VALENNE Core loop\n";
        running_ = false;
    }
}

void Engine::shutdown() {
    running_ = false;
    std::cout << "VALENNE Engine shutdown\n";
}

} // namespace Valenne
