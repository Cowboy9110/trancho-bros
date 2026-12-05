#ifndef NIVEAU_H
#define NIVEAU_H

#include "config.h"

typedef struct {
    char tuiles[NIVEAU_HAUTEUR][NIVEAU_LARGEUR];
} Niveau;

void Niveau_vider(Niveau *niveau);
char Niveau_tuile(Niveau *niveau, int colonne, int ligne);
void Niveau_poser(Niveau *niveau, int colonne, int ligne, char tuile);
bool Niveau_estSolide(Niveau *niveau, int colonne, int ligne);
int  Niveau_numeroTuile(float positionEnPixels);

bool Niveau_charger(Niveau *niveau, const char *chemin);
bool Niveau_sauvegarder(Niveau *niveau, const char *chemin);

#endif
