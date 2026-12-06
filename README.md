# VALENNE

## État du prototype

Le noyau C++ reste indépendant. Le prototype dispose d'une rue procédurale, de données de quartiers, d'un cycle jour-nuit, de sauvegardes locales validées, d'un premier module de véhicules et d'un inventaire de base avec piles, ajout, retrait et consommation d'objets.

Les systèmes de véhicules et d'inventaire sont des modules de logique et ne sont pas encore reliés à une interface graphique. Le projet ne contient pas encore le jeu complet ni des modèles 3D photoréalistes.

## Compilation et vérification

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```
