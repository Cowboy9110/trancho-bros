#ifndef PARTIE_H
#define PARTIE_H

#include "config.h"
#include "liste.h"
#include "niveau.h"
#include "plugins.h"

typedef struct {
    float x;
    float y;
    float vitesseX;
    float vitesseY;
    int   largeur;
    int   hauteur;
    bool  auSol;
    bool  toucheMur;
} Entite;

typedef struct {
    Entite corps;
    Entite corpsAuDepart;
    int    type;
    int    pv;
    int    direction;
    bool   vivant;
} Ennemi;

typedef struct {
    Entite corps;
    bool   prise;
} Piece;

typedef struct {
    bool gauche;
    bool droite;
    bool saut;
    bool courir;
} Commandes;

typedef enum {
    PARTIE_EN_COURS,
    PARTIE_GAGNEE,
    PARTIE_PERDUE
} EtatPartie;

typedef struct {
    Niveau     niveau;
    Entite     joueur;
    Entite     joueurAuDepart;
    int        vies;
    int        score;
    int        piecesRamassees;
    Liste      ennemis;
    Liste      pieces;
    TypeEnnemi types[MAX_TYPES_ENNEMIS];
    int        nbTypes;
} Partie;

bool       Partie_creer(Partie *partie);
void       Partie_free(Partie *partie);
void       Partie_remettreAZero(Partie *partie);
bool       Partie_chargerNiveau(Partie *partie, const char *chemin);
EtatPartie Partie_avancer(Partie *partie, Commandes commandes);

Entite     Entite_creer(int colonne, int ligne, int largeur, int hauteur);
void       Entite_deplacer(Entite *entite, Niveau *niveau);
bool       Entite_touche(Entite *premiere, Entite *seconde);

#endif
