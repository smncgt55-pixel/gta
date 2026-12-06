# VALENNE

## État du prototype

Le projet contient un noyau C++ indépendant, un rasteriseur logiciel 3D et une rue procédurale rudimentaire, les données des quinze quartiers, un profil économique et un cycle jour-nuit. Le système de sauvegarde local versionné conserve le profil, la position, le quartier et l'heure ; les commandes `save` et `load` sont maintenant accessibles dans l'application console.

Ce dépôt ne contient pas encore le jeu complet ni des modèles 3D photoréalistes. Les fonctionnalités et ressources absentes ne sont pas déclarées terminées.

## Compilation et vérification

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```
