# VALENNE

## Etat actuel

Le dépôt contient désormais les fondations du moteur indépendant, un test de rendu urbain, les quinze identifiants de quartiers, un profil joueur minimal, une économie basique et les premières missions.

Ces modules ne constituent pas encore la totalité du jeu complet. Les prochains développements porteront sur les déplacements vérifiables, les interactions, les sauvegardes, les véhicules et l'extension procédurale de la carte.

## Compilations

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```
