#include "Engine/Core/Engine.hpp"

#include <iostream>

namespace Valenne {

bool Engine::initialize() {
    running_ = true;
    return true;
}

void Engine::run() {
    // The game owns the frame loop; this core hook is kept for future modules.
    if (running_) {
        std::cout << "VALENNE independent engine ready\n";
    }
}

void Engine::shutdown() {
    running_ = false;
}

} // namespace Valenne
