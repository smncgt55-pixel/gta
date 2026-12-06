# VALENNE — Projet en développement

VALENNE vise un jeu 3D en monde ouvert, indépendant de tout moteur de jeu préexistant. La cible de conception est une métropole côtière fictive de **50 km²**, organisée en quinze quartiers. Le cahier des charges complet est conservé dans `Documentation/Specifications.md` et sera réalisé progressivement sans présenter les fonctions non implémentées comme terminées.

## Prototype exécutable actuel

Le dépôt contient les premières fondations C++20 : un noyau minimal, une scène urbaine procédurale en géométrie cubique, un rasteriseur logiciel 3D avec tampon de profondeur, un contrôleur de déplacement clavier rudimentaire et un test automatisé qui produit une image PPM.

Ce prototype n'est pas le jeu complet et ne contient pas encore de fenêtre graphique, de modèles photoréalistes, de physique complète ou la carte de 50 km².

## Compilation et lancement

Prérequis : CMake 3.20+ et un compilateur C++20.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
./build/Game/valenne
```

Sous Windows, lancez `build\Game\Release\valenne.exe` avec le générateur Visual Studio. Le programme écrit `valenne_frame.ppm` dans le répertoire courant. Les commandes `W`, `A`, `S`, `D` font avancer le prototype ; `q` quitte.

Aucun moteur de jeu tiers n'est utilisé. Aucun asset externe n'est inclus à ce stade ; les ressources 3D devront être ajoutées avec une provenance et une licence vérifiées.
