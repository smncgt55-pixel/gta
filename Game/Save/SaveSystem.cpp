#include "Game/Save/SaveSystem.hpp"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <limits>

namespace Valenne {
namespace {
constexpr const char* kHeader = "VALENNE_SAVE 1";

bool valid(const SaveGameData& data) {
    return !data.playerName.empty() && data.playerName.size() <= 96 &&
           !data.districtId.empty() && data.districtId.size() <= 64 &&
           std::isfinite(data.money) && data.money >= 0.0f &&
           data.health >= 0 && data.health <= 100 &&
           data.energy >= 0 && data.energy <= 100 &&
           std::isfinite(data.positionX) && std::isfinite(data.positionY) &&
           std::isfinite(data.positionZ) && std::isfinite(data.gameSeconds) &&
           data.gameSeconds >= 0.0 && data.gameSeconds < 86400.0;
}
}

bool saveGame(const std::string& path, const SaveGameData& data) {
    if (!valid(data)) return false;
    std::ofstream out(path, std::ios::trunc);
    if (!out) return false;
    out << kHeader << '\n' << std::quoted(data.playerName) << '\n'
        << std::quoted(data.districtId) << '\n'
        << std::setprecision(std::numeric_limits<float>::max_digits10)
        << data.money << ' ' << data.health << ' ' << data.energy << '\n'
        << data.positionX << ' ' << data.positionY << ' ' << data.positionZ << '\n'
        << std::setprecision(std::numeric_limits<double>::max_digits10)
        << data.gameSeconds << '\n';
    return out.good();
}

bool loadGame(const std::string& path, SaveGameData& data) {
    std::ifstream in(path);
    if (!in) return false;
    std::string header;
    SaveGameData candidate;
    if (!std::getline(in, header) || header != kHeader ||
        !(in >> std::quoted(candidate.playerName) >> std::quoted(candidate.districtId) >>
          candidate.money >> candidate.health >> candidate.energy >>
          candidate.positionX >> candidate.positionY >> candidate.positionZ >> candidate.gameSeconds))
        return false;
    in >> std::ws;
    if (!in.eof() || !valid(candidate)) return false;
    data = std::move(candidate);
    return true;
}

} // namespace Valenne
