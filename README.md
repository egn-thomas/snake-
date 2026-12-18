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

Note : le projet a été développé sur Linux, mais il devrait être compatible avec Windows et MacOS. Jules à validé l'utilisation de SFML pour ce projet durant les TD.

## Brief

Au lancement, le menu affiche les 10 meilleurs scores. Utilisez les flèches
gauche/droite pour choisir une grille petite (60 x 30), moyenne (80 x 40) ou
grande (100 x 50). La grille grande est sélectionnée par défaut. Sur la grande
grille, appuyez sur **M** pour activer ou désactiver les murs; ils sont
désactivés par défaut. Appuyez sur **Entrée** pour jouer ou sur **Échap** pour
quitter. Si le score du joueur entre dans le top 10, le jeu demande un nom et
enregistre le classement dans `scores.json`, dans le répertoire depuis lequel
l'application est lancée.

Pendant la partie, appuyez sur **Espace** pour ouvrir le menu pause. Appuyez de
nouveau sur **Espace** pour reprendre ou sur **Echap** pour quitter.

Une partie se joue sur trois niveaux de 30 secondes. Les murs sont optionnels et,
lorsqu'ils sont activés, leurs dispositions sont définies dans le code pour
chacun des niveaux. Les scores s'additionnent entre les niveaux. Après la
partie, appuyez sur **R** ou **Entrée** pour revenir au menu et configurer une
nouvelle partie.

Les fruits apparaissent selon les probabilités suivantes : pomme 80 %, banane
15 % et diamant 5 %.

- La pomme ajoute au score et à la longueur du serpent un nombre de points égal
  au numéro de la pomme consommée multiplié par le niveau. Le compteur est partagé
  par tous les serpents et remis à zéro à chaque niveau.
- La banane multiplie par 1,2 le score du serpent qui la mange.
- Le diamant inverse physiquement le corps de tous les serpents : leur queue
  devient leur tête.

## Organisation du projet

- `main.cpp` lance l'application via `GameApplication`.
- `gameApplication` coordonne les états du jeu, les événements, les niveaux, les manches et la configuration des nouvelles parties.
- `grid` gère les cases, l'apparition des fruits et les dispositions fixes optionnelles des murs.
- `snake` contient le comportement du joueur et des serpents contrôlés par l'IA. `directions.hpp` définit leurs directions.
- `fruit` représente et dessine les pommes, bananes et diamants.
- `gameManager` coordonne les serpents, notamment le compteur global de pommes et l'effet du diamant.
- `eventManager` traduit les entrées clavier en commandes pour le serpent du joueur.
- `menuRenderer` affiche le menu de démarrage, le menu pause, la saisie du nom et le bilan de partie.
- `highScoreManager` lit, trie et enregistre les meilleurs scores dans `scores.json`.

`CMakeLists.txt` configure la compilation et lie le projet à SFML. Les fichiers sources sont regroupés par responsabilité dans `src/objects`.

## Choix principaux

Étant donné que j'avais déjà développé plusieurs jeux en C++ avec SFML, j'ai choisi de continuer à utiliser cette bibliothèque pour ce projet. Cela m'a permis de me concentrer sur l'architecture du projet en essayant de respecter les principes SOLID et d'utiliser des concepts de programmation orientée objet.
L'objectif pour moi était de créer une architecture professionnelle plutôt que de m'arreter a la consigne de départ.
C'est pourquoi j'ai choisi de passer directement par la création de l'interface graphique avec SFML plutôt que de commencer par une version console.

Un autre axe de réflexion a été la création d'IA qui jouent contre le joueur. Plutôt qu'une IA qui essayait d'attaquer le joueur (comme il était quéstion dans l'une des améliorations proposées), j'ai préféré créer une IA qui joue de la manière la plus otimale possible, ce qui me parraissait algorithmiquement plus intéressant.

## Difficultés rencontrées

J'ai rencontré des difficultés concernant l'organisation des dépendances entre les classes. En effet j'ai fait le choix de laisser le main gérer une partie de la logique du jeu afin de ne pas "sur-ingenieurer" le jeu. Cependant, au moment de la création des menus et des differrents status du jeu, j'ai commencé à avoir des vrais problèmes concernant la lisibilité du code et la gestion des dépendances. J'ai donc du revoir l'architecture de mon projet pour que le main ne fasse plus que lancer le jeu et que la logique soit gérée par une classe `GameApplication` qui coordonne les différents états du jeu.

## Choix des améliorations

- Ajout de murs internes et plusieurs niveaux de difficulté.
- Un ennemi (dans une moindre mesure car il ne veut pas tuer le joueur mais il joue de manière optimale).
- Ajout de differrents fruits avec des effets differents.
- Un tableau des scores (high score) sauvegardé entre les parties
- Des portes traversables (le serpent réapparaît de l'autre côté) comme dans Pac-Man
- Un menu pause
- Une interface graphique
