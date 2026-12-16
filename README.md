# snake++

A simple snake game in cpp using SFML

## Prérequis

- CMake 3.16 ou supérieur
- SFML 2.5 ou supérieur

Une fois SFML installé, vous pouvez compiler le projet avec les commandes suivantes :

```bash
mkdir build
cd build
cmake ..
make
```

Puis l'appel de l'executable (`./snake`) lancera le jeu.

## Brief

Au lancement, le menu affiche les 10 meilleurs scores. Appuyez sur **Entree** pour
jouer ou sur **Echap** pour quitter. Si le score du joueur entre dans le top 10,
le jeu demande un nom et enregistre le classement dans `scores.json`, dans le
repertoire depuis lequel l'application est lancee.

Pendant la partie, appuyez sur **Espace** pour ouvrir le menu pause. Appuyez de
nouveau sur **Espace** pour reprendre ou sur **Echap** pour quitter.

Une partie se joue sur trois niveaux de 30 secondes, chacun avec une disposition
de murs définie dans le code. Les scores s'additionnent entre les niveaux.

## Choix principaux

Étant donné que j'avais déjà développé plusieurs jeux en C++ avec SFML, j'ai choisi de continuer à utiliser cette bibliothèque pour ce projet. Cela m'a permis de me concentrer sur l'architecture du projet en essayant de respecter les principes SOLID et d'utiliser des concepts de programmation orientée objet.
L'objectif pour moi était de créer une architecture professionnelle plutôt que de m'arreter a la consigne de départ.
C'est pourquoi j'ai choisi de passer directement par la création de l'interface graphique avec SFML plutôt que de commencer par une version console.

Un autre axe de réflexion a été la création d'IA qui jouent contre le joueur. Plutôt qu'une IA qui essayait d'attaquer le joueur (comme il était quéstion dans l'une des améliorations proposées), j'ai préféré créer une IA qui joue de la manière la plus otimale possible, ce qui me parraissait algorithmiquement plus intéressant.

## Organisation du projet

- `main.cpp` lance l'application via `GameApplication`.
- `gameApplication` coordonne les états du jeu, les événements, les niveaux et les manches.
- `gameManager` initialise et réinitialise les serpents et la grille entre les niveaux.
- `grid` gère les cases, les pommes et les dispositions fixes de murs des trois niveaux.
- `snake` contient le comportement du joueur et des serpents contrôlés par l'IA. `directions.hpp` définit leurs directions.
- `eventManager` traduit les entrées clavier en commandes pour le serpent du joueur.
- `menuRenderer` affiche le menu de démarrage, le menu pause, la saisie du nom et le bilan de partie.
- `highScoreManager` lit, trie et enregistre les meilleurs scores dans `scores.json`.
- `apple` représente les pommes consommées pendant la partie.

`CMakeLists.txt` configure la compilation et lie le projet à SFML. Les fichiers sources sont regroupés par responsabilité dans `src/objects`.

## Choix des améliorations

- Ajout de murs internes et plusieurs niveaux de difficulté.
- Un ennemi (dans une moindre mesure car il ne veut pas tuer le joueur mais il joue de manière optimale).
- Ajout de differrents fruits avec des effets differents.

## TODO

- Plusieurs fruits avec des effets différents (bonus de vitesse, ralentissement, etc.)
- Plusieurs tailles de grille (petite, moyenne, grande)
