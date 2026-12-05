#include "editeur.h"
#include "graphique.h"
#include <string.h>

#define PALETTE            "#BMCPF1234"
#define LARGEUR_CASE       30
#define VITESSE_DEFILEMENT 8

void Editeur_creer(Editeur *editeur)
{
    Niveau_charger(&editeur->niveau, CHEMIN_EDITION);
    editeur->tuileChoisie = TUILE_SOL;
    editeur->cameraX = 0;
}

static void choisirDansLaPalette(Editeur *editeur, int sourisX)
{
    int numeroCase = sourisX / LARGEUR_CASE;
    int nombreDeCases = strlen(PALETTE);
    if (numeroCase < nombreDeCases) {
        editeur->tuileChoisie = PALETTE[numeroCase];
    }
}

static void poserSousLaSouris(Editeur *editeur, int sourisX, int sourisY, char tuile)
{
    int colonne = Niveau_numeroTuile(sourisX + editeur->cameraX);
    int ligne = Niveau_numeroTuile(sourisY);
    Niveau_poser(&editeur->niveau, colonne, ligne, tuile);
}

void Editeur_mettreAJour(Editeur *editeur, Jeu *jeu)
{
    int sourisX = Entrees_sourisX();
    int sourisY = Entrees_sourisY();
    bool sourisSurLaPalette = sourisY < HAUTEUR_BANDEAU;

    if (Entrees_toucheEnfoncee(TOUCHE_GAUCHE)) {
        editeur->cameraX -= VITESSE_DEFILEMENT;
    }
    if (Entrees_toucheEnfoncee(TOUCHE_DROITE)) {
        editeur->cameraX += VITESSE_DEFILEMENT;
    }
    editeur->cameraX = Jeu_limiterCamera(editeur->cameraX);

    if (Entrees_clicGauche() && sourisSurLaPalette) {
        choisirDansLaPalette(editeur, sourisX);
    }
    if (Entrees_clicGauche() && !sourisSurLaPalette) {
        poserSousLaSouris(editeur, sourisX, sourisY, editeur->tuileChoisie);
    }
    if (Entrees_clicDroit() && !sourisSurLaPalette) {
        poserSousLaSouris(editeur, sourisX, sourisY, TUILE_VIDE);
    }

    if (Entrees_toucheAppuyee(TOUCHE_S)) {
        Niveau_sauvegarder(&editeur->niveau, CHEMIN_EDITION);
    }
    if (Entrees_toucheAppuyee(TOUCHE_ENTREE)) {
        Niveau_sauvegarder(&editeur->niveau, CHEMIN_EDITION);
        Jeu_nouvellePartie(jeu, NIVEAU_EDITEUR);
    }
    if (Entrees_toucheAppuyee(TOUCHE_ECHAP)) {
        jeu->etat = ETAT_MENU;
    }
}

static void dessinerPalette(Editeur *editeur)
{
    int nombreDeCases = strlen(PALETTE);
    for (int i = 0; i < nombreDeCases; i++) {
        Couleur fond = GRIS_CLAIR;
        if (PALETTE[i] == editeur->tuileChoisie) {
            fond = JAUNE;
        }
        char lettre[2] = { PALETTE[i], '\0' };
        Graphique_rectangle(i * LARGEUR_CASE + 3, 3, 24, 24, fond);
        Graphique_texte(lettre, i * LARGEUR_CASE + 10, 8, 2, NOIR);
    }
}

void Editeur_dessiner(Editeur *editeur)
{
    int xDuTexte = strlen(PALETTE) * LARGEUR_CASE + 12;

    Jeu_dessinerNiveau(&editeur->niveau, editeur->cameraX);
    Graphique_rectangle(0, 0, LARGEUR_ECRAN, HAUTEUR_BANDEAU, NOIR);
    dessinerPalette(editeur);
    Graphique_texte("CLIC: POSER  CLIC DROIT: EFFACER  FLECHES: DEFILER  S: SAUVER  ENTREE: TESTER  ECHAP: MENU",
                    xDuTexte, 12, 1, BLANC);
}
