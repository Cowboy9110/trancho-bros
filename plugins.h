/* Lecture des ennemis et des skins dans des fichiers texte, pour en ajouter sans recompiler.
 * Attention : la lecture s'arrête à la première ligne incorrecte, le reste est ignoré sans message. */

#ifndef PLUGINS_H
#define PLUGINS_H

#include "config.h"

#define MAX_TYPES_ENNEMIS 9    /* un chiffre de 1 à 9 dans un niveau */
#define MAX_SKINS         9
#define TAILLE_NOM        32

/* Un type d'ennemi. Son numéro = sa ligne dans le fichier (la 1re ligne est le '1' des niveaux). */
typedef struct {
    char    nom[TAILLE_NOM];
    int     pv;        /* points de vie : plus de 1 = boss */
    int     vitesse;   /* pixels par image */
    int     largeur;
    int     hauteur;
    int     points;    /* score gagné quand on l'écrase */
    Couleur couleur;
} TypeEnnemi;

/* Un skin du joueur : un nom (affiché dans le menu) et une couleur. */
typedef struct {
    char    nom[TAILLE_NOM];
    Couleur couleur;
} Skin;

/* Une ligne : nom pv vitesse largeur hauteur points rouge vert bleu. Renvoie combien ont été lus. */
int Plugins_chargerEnnemis(const char *chemin, TypeEnnemi types[], int maximum);

/* Une ligne : nom rouge vert bleu. Renvoie combien ont été lus. */
int Plugins_chargerSkins(const char *chemin, Skin skins[], int maximum);

#endif
