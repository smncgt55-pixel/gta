#pragma once

#include <string>

namespace Valenne {

enum class MissionState { Locked, Available, Active, Completed };

struct Mission {
    std::string id;
    std::string title;
    MissionState state = MissionState::Locked;
};

inline Mission initialMissions[] = {
    {"welcome","Bienvenue a Valenne",MissionState::Active},
    {"district","Decouvrir les quartiers",MissionState::Available},
    {"housing","Trouver un logement",MissionState::Locked},
    {"work","Trouver un travail",MissionState::Locked}
};

} // namespace Valenne
