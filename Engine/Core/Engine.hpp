#pragma once

namespace Valenne {

struct Clock {
    float deltaSeconds = 0.0f;
    float elapsedSeconds = 0.0f;
};

class Engine {
public:
    Engine();
    ~Engine();

    bool initialize();
    void run();
    void shutdown();

private:
    bool running_ = false;
};

} // namespace Valenne
