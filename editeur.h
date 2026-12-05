#ifndef EDITEUR_H
#define EDITEUR_H

#include "jeu.h"

typedef struct {
    Niveau niveau;
    char   tuileChoisie;
    float  cameraX;
} Editeur;

void Editeur_creer(Editeur *editeur);
void Editeur_mettreAJour(Editeur *editeur, Jeu *jeu);
void Editeur_dessiner(Editeur *editeur);

#endif
