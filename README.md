# Trancho Bros — projet C (ESGI)

Jeu de plateforme 2D en **C** avec **SDL2**.

## Compiler et lancer

Ubuntu :

```sh
sudo apt install build-essential libsdl2-dev
make
./trancho-bros
```

Windows (terminal MSYS2 MinGW64) :

```sh
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2 make
make windows
./trancho-bros.exe
```

`make windows` produit un `trancho-bros.exe` autonome (SDL2 est inclus dedans).
Le jeu se lance depuis le dossier du projet, car il lit `niveaux/` et `plugins/`.

Tests de la logique, sans fenêtre :

```sh
make test
```

## Touches

| Touche | Action |
|---|---|
| Flèches gauche / droite (ou Q / D) | marcher |
| Espace, flèche haut ou Z | sauter |
| Shift | courir |
| Entrée | jouer, continuer |
| Tab | changer de skin (menu) |
| E | éditeur de niveaux (menu) |
| Échap | retour au menu, quitter |

Éditeur : clic sur une case du bandeau pour choisir une tuile, clic gauche pour la poser,
clic droit pour effacer, flèches pour défiler, S pour sauvegarder, Entrée pour sauvegarder
et tester. La carte est enregistrée dans `niveaux/edition.txt`.

## Règles

- Une pièce rapporte 100 points.
- Sauter sur un ennemi l'écrase. Un boss a plusieurs points de vie : il faut plusieurs sauts.
- Toucher un ennemi de côté ou tomber dans un trou fait perdre une vie. À 0 vie : Game Over.
- Atteindre le drapeau termine le niveau. Il y a 3 niveaux.

## Fichiers

| Fichier | Rôle |
|---|---|
| `config.h` | toutes les constantes : tailles, vitesses, tuiles, couleurs |
| `liste.h/.c` | liste générique du cours (tableau qui grandit) |
| `niveau.h/.c` | la carte : grille de tuiles, lecture et écriture du fichier |
| `plugins.h/.c` | lecture des ennemis et des skins dans des fichiers |
| `partie.h/.c` | le gameplay : déplacements, collisions, ennemis, pièces, vies, drapeau |
| `graphique.h/.c` | seul fichier qui utilise SDL2 : fenêtre, rectangles, texte, clavier, souris |
| `jeu.h/.c` | les écrans : menu, partie, victoire, Game Over |
| `editeur.h/.c` | l'éditeur de niveaux |
| `main.c` | la boucle principale |
| `tests/test_logique.c` | les tests |

## Format d'un niveau

Un fichier texte de 20 lignes de 120 caractères. Un caractère = une tuile.

| Caractère | Tuile |
|---|---|
| `.` | vide (ciel ou trou) |
| `#` | sol |
| `B` | brique |
| `M` | bloc |
| `C` | pièce |
| `P` | départ du joueur |
| `F` | drapeau |
| `1` à `9` | ennemi : le chiffre est le numéro de sa ligne dans `plugins/ennemis.txt` |

## Plugins

On ajoute un ennemi, un boss ou un skin en ajoutant une ligne dans un fichier, sans recompiler.

`plugins/ennemis.txt` : `nom pv vitesse largeur hauteur points rouge vert bleu`

`plugins/skins.txt` : `nom rouge vert bleu`

Un ennemi avec plusieurs `pv` est un boss.
Les lignes qui commencent par `#` sont ignorées et ne comptent pas dans la numérotation.
