/* Toutes les constantes du jeu. Tailles en pixels, vitesses en pixels par image. */

#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

/* La carte et l'écran */
#define TAILLE_TUILE        32    /* une tuile = un carré de 32 pixels */
#define NIVEAU_LARGEUR      120   /* colonnes d'un niveau */
#define NIVEAU_HAUTEUR      20    /* lignes d'un niveau */
#define LARGEUR_ECRAN       960
#define HAUTEUR_ECRAN       640   /* = hauteur du niveau : on voit toujours toute la carte en hauteur */
#define HAUTEUR_BANDEAU     30    /* barre noire en haut (score, ou palette de l'éditeur) */

#define IMAGES_PAR_SECONDE  60

/* Les caractères d'un fichier niveau (1 caractère = 1 tuile) */
#define TUILE_VIDE          '.'
#define TUILE_SOL           '#'
#define TUILE_BRIQUE        'B'
#define TUILE_BLOC          'M'
#define TUILE_PIECE         'C'
#define TUILE_DEPART        'P'
#define TUILE_DRAPEAU       'F'
#define TUILE_ENNEMI_1      '1'   /* '1' à '9' = numéro de la ligne dans plugins/ennemis.txt */
#define TUILE_ENNEMI_9      '9'

/* Le joueur */
#define LARGEUR_JOUEUR      24
#define HAUTEUR_JOUEUR      32
#define VIES_DEPART         3
#define VITESSE_MARCHE      3
#define VITESSE_COURSE      5     /* avec Shift */
#define VITESSE_SAUT        16
#define VITESSE_REBOND      10    /* petit saut quand on écrase un ennemi */

/* La physique */
#define GRAVITE             1     /* ajoutée à la vitesse de chute à chaque image */
#define VITESSE_CHUTE_MAX   12

/* Pièces et ennemis */
#define POINTS_PIECE        100
#define TAILLE_PIECE        16
#define MARGE_ECRASEMENT    20    /* tolérance pour savoir si on est tombé "sur" l'ennemi */

/* Niveaux et fichiers */
#define NB_NIVEAUX          3
#define NIVEAU_EDITEUR      0     /* numéro spécial : la carte faite avec l'éditeur */
#define CHEMIN_EDITION      "niveaux/edition.txt"
#define CHEMIN_ENNEMIS      "plugins/ennemis.txt"
#define CHEMIN_SKINS        "plugins/skins.txt"

/* Une couleur, chaque valeur va de 0 à 255 */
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
