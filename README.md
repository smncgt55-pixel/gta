# VALENNE

Valenne est un projet de jeu 3D en monde ouvert développé avec un moteur indépendant.

## Exigences

- C++20
- CMake 3.20+
- Windows/Linux
- Pas d'Unreal Engine, Unity ou Godot

## Structure

- `Engine/` : moteur indépendant
- `Game/` : gameplay de VALENNE
- `Content/` : ressources et modèles
- `Data/` : cartes, missions, dialogues et objets
- `Tools/` : outils de développement
- `Tests/` : tests vérifiables

## Compilation

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
