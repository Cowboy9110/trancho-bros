#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

#define TAILLE_TUILE        32
#define NIVEAU_LARGEUR      120
#define NIVEAU_HAUTEUR      20
#define LARGEUR_ECRAN       960
#define HAUTEUR_ECRAN       640
#define HAUTEUR_BANDEAU     30

#define IMAGES_PAR_SECONDE  60
#define DUREE_IMAGE         (1.0f / IMAGES_PAR_SECONDE)

#define TUILE_VIDE          '.'
#define TUILE_SOL           '#'
#define TUILE_BRIQUE        'B'
#define TUILE_BLOC          'M'
#define TUILE_PIECE         'C'
#define TUILE_DEPART        'P'
#define TUILE_DRAPEAU       'F'
#define TUILE_ENNEMI_1      '1'
#define TUILE_ENNEMI_9      '9'

#define LARGEUR_JOUEUR      24
#define HAUTEUR_JOUEUR      32
#define VIES_DEPART         3
#define VITESSE_MARCHE      170.0f
#define VITESSE_COURSE      300.0f
#define VITESSE_SAUT        720.0f
#define VITESSE_REBOND      460.0f

#define GRAVITE             2000.0f
#define VITESSE_CHUTE_MAX   800.0f

#define POINTS_PIECE        100
#define TAILLE_PIECE        16
#define MARGE_ECRASEMENT    20

#define NB_NIVEAUX          3
#define NIVEAU_EDITEUR      0
#define CHEMIN_EDITION      "niveaux/edition.txt"
#define CHEMIN_ENNEMIS      "plugins/ennemis.txt"
#define CHEMIN_SKINS        "plugins/skins.txt"

typedef struct {
    int rouge;
    int vert;
    int bleu;
} Couleur;

static const Couleur NOIR       = {   0,   0,   0 };
static const Couleur BLANC      = { 245, 245, 245 };
static const Couleur GRIS       = { 130, 130, 130 };
static const Couleur GRIS_CLAIR = { 200, 200, 200 };
static const Couleur ROUGE      = { 220,  40,  40 };
static const Couleur JAUNE      = { 255, 240,  80 };
static const Couleur OR         = { 255, 200,   0 };
static const Couleur MARRON     = { 139,  90,  43 };
static const Couleur ORANGE     = { 200,  90,  40 };
static const Couleur CIEL       = { 120, 190, 255 };

#endif
