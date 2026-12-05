#ifndef JEU_H
#define JEU_H

#include "partie.h"

typedef enum {
    ETAT_MENU,
    ETAT_JEU,
    ETAT_VICTOIRE,
    ETAT_GAMEOVER,
    ETAT_EDITEUR
} EtatJeu;

typedef struct {
    EtatJeu etat;
    bool    quitter;
    Partie  partie;
    int     numeroNiveau;
    float   cameraX;
    Skin    skins[MAX_SKINS];
    int     nbSkins;
    int     skinChoisi;
} Jeu;

bool  Jeu_creer(Jeu *jeu);
void  Jeu_free(Jeu *jeu);
void  Jeu_nouvellePartie(Jeu *jeu, int numeroNiveau);
void  Jeu_mettreAJour(Jeu *jeu);
void  Jeu_dessiner(Jeu *jeu);

void  Jeu_dessinerNiveau(Niveau *niveau, float cameraX);
float Jeu_limiterCamera(float cameraX);

#endif
