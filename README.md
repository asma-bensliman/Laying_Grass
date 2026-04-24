# Laying Grass

Un jeu de plateau en console développé en C++11, où les joueurs s'affrontent pour couvrir un maximum de territoire sur une grille de 20×20 en plaçant des tuiles.

## Règles du jeu

Chaque joueur tire une tuile de la pioche et la place sur le plateau à son tour. Des cases bonus déclenchent des effets spéciaux :

- **ExchangeBonus** — échange de position avec un autre joueur
- **StoneBonus** — bloque une case définitivement
- **StealBonus** — vole des coupons à un autre joueur

Le score est calculé selon la taille du plus grand carré de tuiles contrôlé par chaque joueur.

## Prérequis

- GCC avec support C++11
- Code::Blocks (optionnel)

Aucune dépendance externe — bibliothèque standard uniquement.

## Compilation et exécution

### Via Code::Blocks
Ouvrir `Laying-Grass/Laying-Grass.cbp` et compiler avec F9.

### En ligne de commande
```bash
cd Laying-Grass
g++ -std=c++11 -Wall -fexceptions -o bin/Debug/Laying-Grass src/*.cpp
./bin/Debug/Laying-Grass
```

> Sur Windows, l'affichage des couleurs ANSI est activé automatiquement au démarrage.

## Structure du projet

```
Laying-Grass/
├── src/         Fichiers source C++ (.cpp)
├── include/     Fichiers d'en-tête (.hpp)
├── bin/         Exécutables compilés (Debug / Release)
└── obj/         Fichiers objets
```

## Architecture

| Classe | Rôle |
|---|---|
| `Game` | Boucle de jeu, gestion des tours, condition de victoire |
| `Board` | Grille 20×20, validation du placement, calcul des scores |
| `Player` | Nom, couleur, coupons, historique des tuiles |
| `FileDeTuiles` | File/pioche de tuiles |
| `Tile` / `Cell` | Représentation d'une tuile et d'une case |
| Sous-classes de `BonusCell` | Effets des cases spéciales |
