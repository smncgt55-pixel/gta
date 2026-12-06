#include "Engine/Core/Engine.hpp"

int main() {
    Valenne::Engine engine;

    if (!engine.initialize()) {
        return 1;
    }

    engine.run();
    engine.shutdown();
    return 0;
}
