#include "jeu.h"
#include "graphique.h"
#include <stdio.h>
#include <string.h>

#define TAILLE_TEXTE 64

bool Jeu_creer(Jeu *jeu)
{
    jeu->etat = ETAT_MENU;
    jeu->quitter = false;
    jeu->numeroNiveau = 1;
    jeu->cameraX = 0;
    jeu->skinChoisi = 0;

    jeu->nbSkins = Plugins_chargerSkins(CHEMIN_SKINS, jeu->skins, MAX_SKINS);
    if (jeu->nbSkins == 0) {
        strcpy(jeu->skins[0].nom, "Trancho");
        jeu->skins[0].couleur = ROUGE;
        jeu->nbSkins = 1;
    }

    return Partie_creer(&jeu->partie);
}

void Jeu_free(Jeu *jeu)
{
    Partie_free(&jeu->partie);
}

float Jeu_limiterCamera(float cameraX)
{
    float cameraMax = NIVEAU_LARGEUR * TAILLE_TUILE - LARGEUR_ECRAN;
    if (cameraX < 0) {
        return 0;
    }
    if (cameraX > cameraMax) {
        return cameraMax;
    }
    return cameraX;
}

static void lancerNiveau(Jeu *jeu, int numeroNiveau)
{
    char chemin[TAILLE_TEXTE];
    if (numeroNiveau == NIVEAU_EDITEUR) {
        strcpy(chemin, CHEMIN_EDITION);
    } else {
        snprintf(chemin, sizeof(chemin), "niveaux/niveau%d.txt", numeroNiveau);
    }

    if (!Partie_chargerNiveau(&jeu->partie, chemin)) {
        fprintf(stderr, "Impossible d'ouvrir le niveau \"%s\".\n", chemin);
        return;
    }

    jeu->numeroNiveau = numeroNiveau;
    jeu->cameraX = 0;
    jeu->etat = ETAT_JEU;
}

void Jeu_nouvellePartie(Jeu *jeu, int numeroNiveau)
{
    Partie_remettreAZero(&jeu->partie);
    lancerNiveau(jeu, numeroNiveau);
}

static bool ilResteUnNiveau(Jeu *jeu)
{
    return jeu->numeroNiveau != NIVEAU_EDITEUR && jeu->numeroNiveau < NB_NIVEAUX;
}

static void mettreAJourMenu(Jeu *jeu)
{
    if (Entrees_toucheAppuyee(TOUCHE_ENTREE)) {
        Jeu_nouvellePartie(jeu, 1);
    }
    if (Entrees_toucheAppuyee(TOUCHE_E)) {
        jeu->etat = ETAT_EDITEUR;
    }
    if (Entrees_toucheAppuyee(TOUCHE_TAB)) {
        jeu->skinChoisi++;
        if (jeu->skinChoisi >= jeu->nbSkins) {
            jeu->skinChoisi = 0;
        }
    }
    if (Entrees_toucheAppuyee(TOUCHE_ECHAP)) {
        jeu->quitter = true;
    }
}

static void mettreAJourPartie(Jeu *jeu)
{
    Commandes commandes;
    commandes.gauche = Entrees_toucheEnfoncee(TOUCHE_GAUCHE);
    commandes.droite = Entrees_toucheEnfoncee(TOUCHE_DROITE);
    commandes.saut = Entrees_toucheEnfoncee(TOUCHE_SAUT);
    commandes.courir = Entrees_toucheEnfoncee(TOUCHE_COURSE);

    EtatPartie etatPartie = Partie_avancer(&jeu->partie, commandes);
    if (etatPartie == PARTIE_GAGNEE) {
        jeu->etat = ETAT_VICTOIRE;
    }
    if (etatPartie == PARTIE_PERDUE) {
        jeu->etat = ETAT_GAMEOVER;
    }

    jeu->cameraX = Jeu_limiterCamera(jeu->partie.joueur.x - LARGEUR_ECRAN / 2);

    if (Entrees_toucheAppuyee(TOUCHE_ECHAP)) {
        jeu->etat = ETAT_MENU;
    }
}

static void mettreAJourVictoire(Jeu *jeu)
{
    if (Entrees_toucheAppuyee(TOUCHE_ENTREE)) {
        if (ilResteUnNiveau(jeu)) {
            lancerNiveau(jeu, jeu->numeroNiveau + 1);
        } else {
            jeu->etat = ETAT_MENU;
        }
    }
}

static void mettreAJourGameOver(Jeu *jeu)
{
    if (Entrees_toucheAppuyee(TOUCHE_ENTREE)) {
        jeu->etat = ETAT_MENU;
    }
}

void Jeu_mettreAJour(Jeu *jeu)
{
    switch (jeu->etat) {
    case ETAT_MENU:
        mettreAJourMenu(jeu);
        break;
    case ETAT_JEU:
        mettreAJourPartie(jeu);
        break;
    case ETAT_VICTOIRE:
        mettreAJourVictoire(jeu);
        break;
    case ETAT_GAMEOVER:
        mettreAJourGameOver(jeu);
        break;
    case ETAT_EDITEUR:
        break;
    }
}

static void dessinerTuileSolide(int x, int y, Couleur couleur)
{
    Graphique_rectangle(x, y, TAILLE_TUILE, TAILLE_TUILE, NOIR);
    Graphique_rectangle(x + 1, y + 1, TAILLE_TUILE - 2, TAILLE_TUILE - 2, couleur);
}

static void dessinerDrapeau(int x, int y)
{
    int hauteurMat = 3 * TAILLE_TUILE;
    int yHautDuMat = y + TAILLE_TUILE - hauteurMat;

    Graphique_rectangle(x + 14, yHautDuMat, 4, hauteurMat, BLANC);
    Graphique_rectangle(x + 18, yHautDuMat, 24, 16, ROUGE);
}

static void dessinerLettre(char lettre, int x, int y)
{
    char texte[2] = { lettre, '\0' };
    Graphique_texte(texte, x + 11, y + 9, 2, NOIR);
}

static void dessinerTuile(char tuile, int x, int y)
{
    if (tuile == TUILE_SOL) {
        dessinerTuileSolide(x, y, MARRON);
    } else if (tuile == TUILE_BRIQUE) {
        dessinerTuileSolide(x, y, ORANGE);
    } else if (tuile == TUILE_BLOC) {
        dessinerTuileSolide(x, y, GRIS);
    } else if (tuile == TUILE_DRAPEAU) {
        dessinerDrapeau(x, y);
    } else if (tuile != TUILE_VIDE) {
        dessinerLettre(tuile, x, y);
    }
}

void Jeu_dessinerNiveau(Niveau *niveau, float cameraX)
{
    for (int ligne = 0; ligne < NIVEAU_HAUTEUR; ligne++) {
        for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
            int x = colonne * TAILLE_TUILE - (int)cameraX;
            int y = ligne * TAILLE_TUILE;
            dessinerTuile(Niveau_tuile(niveau, colonne, ligne), x, y);
        }
    }
}

static void dessinerPersonnage(Entite *corps, Couleur couleur, float cameraX)
{
    int x = (int)(corps->x - cameraX);
    int y = (int)corps->y;

    Graphique_rectangle(x, y, corps->largeur, corps->hauteur, couleur);
}

static void dessinerPieces(Jeu *jeu)
{
    for (int i = 0; i < jeu->partie.pieces.taille; i++) {
        Piece *piece = Liste_element(&jeu->partie.pieces, i);
        if (!piece->prise) {
            int x = (int)(piece->corps.x - jeu->cameraX);
            int y = (int)piece->corps.y;
            Graphique_rectangle(x, y, TAILLE_PIECE, TAILLE_PIECE, OR);
            Graphique_rectangle(x + 4, y + 4, TAILLE_PIECE - 8, TAILLE_PIECE - 8, JAUNE);
        }
    }
}

static void dessinerEnnemis(Jeu *jeu)
{
    for (int i = 0; i < jeu->partie.ennemis.taille; i++) {
        Ennemi *ennemi = Liste_element(&jeu->partie.ennemis, i);
        if (ennemi->vivant) {
            Couleur couleur = jeu->partie.types[ennemi->type].couleur;
            dessinerPersonnage(&ennemi->corps, couleur, jeu->cameraX);
        }
    }
}

static void dessinerBandeau(Jeu *jeu)
{
    char texte[TAILLE_TEXTE];
    snprintf(texte, sizeof(texte), "SCORE %d    PIECES %d    VIES %d",
             jeu->partie.score, jeu->partie.piecesRamassees, jeu->partie.vies);

    Graphique_rectangle(0, 0, LARGEUR_ECRAN, HAUTEUR_BANDEAU, NOIR);
    Graphique_texte(texte, 12, 8, 2, BLANC);
}

static void dessinerPartie(Jeu *jeu)
{
    Jeu_dessinerNiveau(&jeu->partie.niveau, jeu->cameraX);
    dessinerPieces(jeu);
    dessinerEnnemis(jeu);
    dessinerPersonnage(&jeu->partie.joueur, jeu->skins[jeu->skinChoisi].couleur, jeu->cameraX);
    dessinerBandeau(jeu);
}

static void dessinerMenu(Jeu *jeu)
{
    char texte[TAILLE_TEXTE];
    snprintf(texte, sizeof(texte), "TAB : CHANGER DE SKIN - %s", jeu->skins[jeu->skinChoisi].nom);

    Graphique_texteCentre("TRANCHO BROS", 140, 8, ROUGE);
    Graphique_texteCentre("ENTREE : JOUER", 300, 3, NOIR);
    Graphique_texteCentre("E : EDITEUR DE NIVEAUX", 350, 3, NOIR);
    Graphique_texteCentre(texte, 400, 3, NOIR);
    Graphique_texteCentre("ECHAP : QUITTER", 450, 3, NOIR);
}

static void dessinerPanneau(Jeu *jeu, const char *titre, Couleur couleurDuTitre)
{
    char texte[TAILLE_TEXTE];
    snprintf(texte, sizeof(texte), "SCORE %d    PIECES %d", jeu->partie.score, jeu->partie.piecesRamassees);

    Graphique_rectangle(140, 180, 680, 280, NOIR);
    Graphique_texteCentre(titre, 220, 6, couleurDuTitre);
    Graphique_texteCentre(texte, 320, 3, BLANC);
    Graphique_texteCentre("ENTREE : CONTINUER", 390, 3, BLANC);
}

void Jeu_dessiner(Jeu *jeu)
{
    switch (jeu->etat) {
    case ETAT_MENU:
        dessinerMenu(jeu);
        break;
    case ETAT_JEU:
        dessinerPartie(jeu);
        break;
    case ETAT_VICTOIRE:
        dessinerPartie(jeu);
        if (ilResteUnNiveau(jeu)) {
            dessinerPanneau(jeu, "NIVEAU TERMINE", JAUNE);
        } else {
            dessinerPanneau(jeu, "VICTOIRE !", JAUNE);
        }
        break;
    case ETAT_GAMEOVER:
        dessinerPartie(jeu);
        dessinerPanneau(jeu, "GAME OVER", ROUGE);
        break;
    case ETAT_EDITEUR:
        break;
    }
}
