#include "niveau.h"
#include <stdio.h>

#define TAILLE_LIGNE_FICHIER 256

static bool estDansLaCarte(int colonne, int ligne)
{
    return colonne >= 0 && colonne < NIVEAU_LARGEUR
        && ligne >= 0 && ligne < NIVEAU_HAUTEUR;
}

void Niveau_vider(Niveau *niveau)
{
    for (int ligne = 0; ligne < NIVEAU_HAUTEUR; ligne++) {
        for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
            niveau->tuiles[ligne][colonne] = TUILE_VIDE;
        }
    }
}

char Niveau_tuile(Niveau *niveau, int colonne, int ligne)
{
    if (!estDansLaCarte(colonne, ligne)) {
        return TUILE_VIDE;
    }
    return niveau->tuiles[ligne][colonne];
}

void Niveau_poser(Niveau *niveau, int colonne, int ligne, char tuile)
{
    if (estDansLaCarte(colonne, ligne)) {
        niveau->tuiles[ligne][colonne] = tuile;
    }
}

bool Niveau_estSolide(Niveau *niveau, int colonne, int ligne)
{
    bool horsCarteSurLeCote = colonne < 0 || colonne >= NIVEAU_LARGEUR;
    if (horsCarteSurLeCote) {
        return true;
    }

    char tuile = Niveau_tuile(niveau, colonne, ligne);
    return tuile == TUILE_SOL || tuile == TUILE_BRIQUE || tuile == TUILE_BLOC;
}

int Niveau_numeroTuile(float positionEnPixels)
{
    if (positionEnPixels < 0) {
        return -1;
    }
    return (int)(positionEnPixels / TAILLE_TUILE);
}

static bool estFinDeLigne(char caractere)
{
    return caractere == '\n' || caractere == '\r' || caractere == '\0';
}

bool Niveau_charger(Niveau *niveau, const char *chemin)
{
    Niveau_vider(niveau);

    FILE *fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        return false;
    }

    char texte[TAILLE_LIGNE_FICHIER];
    int ligne = 0;
    while (ligne < NIVEAU_HAUTEUR && fgets(texte, sizeof(texte), fichier) != NULL) {
        int colonne = 0;
        while (colonne < NIVEAU_LARGEUR && !estFinDeLigne(texte[colonne])) {
            niveau->tuiles[ligne][colonne] = texte[colonne];
            colonne++;
        }
        ligne++;
    }

    fclose(fichier);
    return true;
}

bool Niveau_sauvegarder(Niveau *niveau, const char *chemin)
{
    FILE *fichier = fopen(chemin, "w");
    if (fichier == NULL) {
        return false;
    }

    for (int ligne = 0; ligne < NIVEAU_HAUTEUR; ligne++) {
        for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
            fputc(niveau->tuiles[ligne][colonne], fichier);
        }
        fputc('\n', fichier);
    }

    fclose(fichier);
    return true;
}
