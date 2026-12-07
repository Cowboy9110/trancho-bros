/* La carte d'un niveau : une grille de caractères, lue et écrite dans un fichier texte. */

#ifndef NIVEAU_H
#define NIVEAU_H

#include "config.h"

typedef struct {
    char tuiles[NIVEAU_HAUTEUR][NIVEAU_LARGEUR];  /* tuiles[ligne][colonne], ligne 0 = en haut */
} Niveau;

void Niveau_vider(Niveau *niveau);                                    /* tout remettre à vide */
char Niveau_tuile(Niveau *niveau, int colonne, int ligne);            /* hors de la carte : renvoie vide */
void Niveau_poser(Niveau *niveau, int colonne, int ligne, char tuile);/* hors de la carte : ne fait rien */
bool Niveau_estSolide(Niveau *niveau, int colonne, int ligne);        /* sol, brique ou bloc ; les bords gauche/droite sont des murs */
int  Niveau_numeroTuile(int positionEnPixels);                        /* pixels -> numéro de colonne ou ligne (-1 si négatif) */

bool Niveau_charger(Niveau *niveau, const char *chemin);      /* false si le fichier n'existe pas */
bool Niveau_sauvegarder(Niveau *niveau, const char *chemin);  /* false si on ne peut pas écrire le fichier */

#endif
