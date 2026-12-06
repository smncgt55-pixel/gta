#include "Engine/Core/Engine.hpp"

#include <cassert>

int main() {
    Valenne::Engine engine;
    assert(engine.initialize());
    engine.shutdown();
    return 0;
}
