#ifndef GRAPHIQUE_H
#define GRAPHIQUE_H

#include "config.h"

typedef enum {
    TOUCHE_GAUCHE,
    TOUCHE_DROITE,
    TOUCHE_SAUT,
    TOUCHE_COURSE,
    TOUCHE_ENTREE,
    TOUCHE_ECHAP,
    TOUCHE_TAB,
    TOUCHE_E,
    TOUCHE_S,
    NB_TOUCHES
} Touche;

bool Graphique_ouvrir(const char *titre);
void Graphique_fermer(void);
void Graphique_effacer(Couleur couleur);
void Graphique_afficher(void);
void Graphique_rectangle(int x, int y, int largeur, int hauteur, Couleur couleur);
void Graphique_texte(const char *texte, int x, int y, int zoom, Couleur couleur);
void Graphique_texteCentre(const char *texte, int y, int zoom, Couleur couleur);

void Entrees_lire(void);
bool Entrees_fenetreFermee(void);
bool Entrees_toucheEnfoncee(Touche touche);
bool Entrees_toucheAppuyee(Touche touche);
int  Entrees_sourisX(void);
int  Entrees_sourisY(void);
bool Entrees_clicGauche(void);
bool Entrees_clicDroit(void);

#endif
