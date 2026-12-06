# VALENNE

## Etat actuel

Le dépôt contient les fondations d'un moteur indépendant, un rasteriseur 3D logiciel et une première scène urbaine procédurale. Les données décrivent quinze quartiers et incluent un profil joueur, une économie et des missions initiales. Une horloge de simulation gère le cycle jour-nuit (une journée de jeu par heure réelle), et le monde sait associer une position à un quartier.

Ce prototype reste très loin du jeu final : pas encore de fenêtre graphique, de rendu accéléré, de modèles réalistes, de carte complète, de physique évoluée, de véhicules ou de multijoueur. Les modules absents ne sont pas déclarés terminés.

## Compilation et tests

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

Aucun moteur de jeu tiers n'est utilisé. Aucun modèle 3D externe n'est intégré ; chaque ressource future devra avoir une provenance et une licence vérifiées.
