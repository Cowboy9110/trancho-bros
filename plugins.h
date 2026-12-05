#ifndef PLUGINS_H
#define PLUGINS_H

#include "config.h"

#define MAX_TYPES_ENNEMIS 9
#define MAX_SKINS         9
#define TAILLE_NOM        32

typedef struct {
    char    nom[TAILLE_NOM];
    int     pv;
    float   vitesse;
    int     largeur;
    int     hauteur;
    int     points;
    Couleur couleur;
} TypeEnnemi;

typedef struct {
    char    nom[TAILLE_NOM];
    Couleur couleur;
} Skin;

int Plugins_chargerEnnemis(const char *chemin, TypeEnnemi types[], int maximum);
int Plugins_chargerSkins(const char *chemin, Skin skins[], int maximum);

#endif
