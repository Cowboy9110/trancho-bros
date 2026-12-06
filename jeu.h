#ifndef JEU_H
#define JEU_H

#include "Gui_partie.h"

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
    int     cameraX;
    Skin    skins[MAX_SKINS];
    int     nbSkins;
    int     skinChoisi;
} Jeu;

void Jeu_creer(Jeu *jeu);
void Jeu_free(Jeu *jeu);
void Jeu_nouvellePartie(Jeu *jeu, int numeroNiveau);
void Jeu_mettreAJour(Jeu *jeu);
void Jeu_dessiner(Jeu *jeu);

void Jeu_dessinerNiveau(Niveau *niveau, int cameraX);
int  Jeu_limiterCamera(int cameraX);

#endif
