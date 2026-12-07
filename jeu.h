/* Les écrans du jeu : menu, partie, victoire, Game Over.
 * (L'écran de l'éditeur est géré par editeur.c, main.c choisit qui s'en occupe.) */

#ifndef JEU_H
#define JEU_H

#include "partie.h"

#define TAILLE_MESSAGE 48   /* longueur max d'un message d'erreur à l'écran */

typedef enum {
    ETAT_MENU,
    ETAT_JEU,
    ETAT_VICTOIRE,
    ETAT_GAMEOVER,
    ETAT_EDITEUR
} EtatJeu;

typedef struct {
    EtatJeu etat;               /* l'écran où on est */
    bool    quitter;            /* passe à true pour fermer le programme */
    Partie  partie;             /* le niveau en cours (carte, joueur, ennemis, score...) */
    int     numeroNiveau;       /* 1 à 3, ou 0 quand on teste une carte de l'éditeur */
    int     scoreDebutNiveau;   /* score et pièces au début du niveau : */
    int     piecesDebutNiveau;  /*   on les remet si on perd une vie */
    char    message[TAILLE_MESSAGE];  /* message d'erreur du menu... */
    int     messageImages;            /* ...et combien d'images il reste à l'afficher */
    int     cameraX;            /* décalage de l'écran sur la carte, en pixels */
    Skin    skins[MAX_SKINS];
    int     nbSkins;
    int     skinChoisi;         /* changé avec Tab dans le menu */
} Jeu;

void Jeu_creer(Jeu *jeu);    /* charge ennemis et skins (skin rouge par défaut s'il n'y en a pas), affiche le menu */
void Jeu_free(Jeu *jeu);

/* Recommence une partie (3 vies, score 0) au niveau demandé. Renvoie false, sans changer d'écran,
 * si le fichier du niveau est introuvable. */
bool Jeu_nouvellePartie(Jeu *jeu, int numeroNiveau);

void Jeu_mettreAJour(Jeu *jeu);   /* une image de logique (touches, déplacements, changement d'écran) */
void Jeu_dessiner(Jeu *jeu);      /* dessine l'écran courant */

/* Pour l'éditeur aussi : dessine la carte, et empêche la caméra de sortir de la carte. */
void Jeu_dessinerNiveau(Niveau *niveau, int cameraX);
int  Jeu_limiterCamera(int cameraX);

#endif
