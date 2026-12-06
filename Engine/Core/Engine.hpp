#pragma once

namespace Valenne {

struct Clock {
    float deltaSeconds = 0.0f;
    float elapsedSeconds = 0.0f;
};

class Engine {
public:
    Engine() = default;
    ~Engine() = default;

    bool initialize();
    void run();
    void shutdown();
    [[nodiscard]] bool isRunning() const noexcept { return running_; }

private:
    bool running_ = false;
};

} // namespace Valenne
