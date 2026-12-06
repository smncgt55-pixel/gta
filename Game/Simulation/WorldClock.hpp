#pragma once

#include <algorithm>
#include <cstdint>

namespace Valenne {

enum class Weather : std::uint8_t { Clear, Cloudy, Fog, Rain, Storm };

struct WorldClock {
    // One in-game day lasts one real hour. Game time is represented in seconds [0, 86400).
    double gameSeconds = 8.0 * 60.0 * 60.0;
    Weather weather = Weather::Clear;

    void update(double realDeltaSeconds) {
        if (realDeltaSeconds <= 0.0) return;
        gameSeconds += realDeltaSeconds * 24.0;
        while (gameSeconds >= 86400.0) gameSeconds -= 86400.0;
    }

    [[nodiscard]] int hour() const {
        return static_cast<int>(gameSeconds / 3600.0) % 24;
    }

    [[nodiscard]] int minute() const {
        return static_cast<int>(gameSeconds / 60.0) % 60;
    }

    [[nodiscard]] bool isNight() const { return hour() < 6 || hour() >= 20; }
};

} // namespace Valenne
