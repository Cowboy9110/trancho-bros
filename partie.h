/* ##########################################################################
 * ##                                                                      ##
 * ##   GUILLAUME  ·  partie GAMEPLAY  (roadmap : étape 2, le jeu qui vit) ##
 * ##   partie.h   ·  types et prototypes du gameplay                      ##
 * ##                                                                      ##
 * ########################################################################## */

#ifndef PARTIE_H
#define PARTIE_H

#include "config.h"
#include "liste.h"
#include "niveau.h"
#include "plugins.h"

/* Rectangle qui existe dans le niveau (joueur, ennemi, pièce) : position et vitesse en pixels
 * par image, taille, et deux indicateurs 0/1 remplis par Entite_deplacer.
 * (utilisée par Entite_creer, Entite_touche, estDansLeDecor, Entite_deplacer, deplacerJoueur, ecraserEnnemis) */
typedef struct {
    int  x;
    int  y;
    int  vitesseX;
    int  vitesseY;
    int  largeur;
    int  hauteur;
    unsigned int auSol : 1;
    unsigned int toucheMur : 1;
} Entite;

/* Un ennemi du niveau : son corps, son type (indice dans partie->types), ses pv, sa direction (-1 / +1).
 * (utilisée par ajouterEnnemi, deplacerEnnemis, ecraserEnnemis, joueurToucheUnEnnemi) */
typedef struct {
    Entite corps;
    int    type;
    int    pv;
    int    direction;
    unsigned int vivant : 1;
} Ennemi;

/* Une pièce à ramasser : on ne la retire pas de la liste, on la marque prise.
 * (utilisée par ajouterPiece, ramasserPieces) */
typedef struct {
    Entite corps;
    unsigned int prise : 1;
} Piece;

/* Les touches demandées pendant cette image (0/1), remplies par jeu.c à partir du clavier.
 * (utilisée par Partie_avancer, deplacerJoueur) */
typedef struct {
    unsigned int gauche : 1;
    unsigned int droite : 1;
    unsigned int saut : 1;
    unsigned int courir : 1;
} Commandes;

/* Ce qui s'est passé pendant une image : en cours, vie perdue, niveau gagné ou Game Over.
 * (renvoyé par Partie_avancer) */
typedef enum {
    PARTIE_EN_COURS,
    PARTIE_VIE_PERDUE,
    PARTIE_GAGNEE,
    PARTIE_PERDUE
} EtatPartie;

/* Tout ce qu'il faut pour jouer un niveau : la carte, le joueur, les compteurs, les listes d'ennemis
 * et de pièces, les types d'ennemis lus dans plugins/ennemis.txt.
 * (utilisée par toutes les fonctions Partie_*, ajouterPiece, ajouterEnnemi, deplacerJoueur, deplacerEnnemis,
 *  ramasserPieces, ecraserEnnemis, joueurToucheUnEnnemi, joueurAuDrapeau) */
typedef struct {
    Niveau     niveau;
    Entite     joueur;
    int        vies;
    int        score;
    int        piecesRamassees;
    Liste      ennemis;
    Liste      pieces;
    TypeEnnemi types[MAX_TYPES_ENNEMIS];
    int        nbTypes;
} Partie;

/* Charge les types d'ennemis, crée les deux listes vides et remet vies et score à zéro. (partie.c ligne 87) */
void       Partie_creer(Partie *partie);

/* Rend la mémoire des deux listes. (partie.c ligne 95) */
void       Partie_free(Partie *partie);

/* Nouvelle partie : vies = VIES_DEPART, score et pièces à 0. (partie.c ligne 101) */
void       Partie_remettreAZero(Partie *partie);

/* Lit le fichier du niveau, place le joueur sur 'P', transforme 'C' en pièces et '1'..'9' en ennemis.
 * Renvoie 1 si OK, 0 si le fichier n'existe pas. (partie.c ligne 131) */
unsigned int Partie_chargerNiveau(Partie *partie, const char *chemin);

/* Une image de jeu : joueur, ennemis, pièces, écrasement, vie perdue, drapeau. Renvoie un EtatPartie.
 * (partie.c ligne 260) */
EtatPartie Partie_avancer(Partie *partie, Commandes commandes);

/* Crée une entité immobile centrée dans la tuile (colonne, ligne), les pieds sur le bas de la tuile.
 * (partie.c ligne 12) */
Entite     Entite_creer(int colonne, int ligne, int largeur, int hauteur);

/* Applique la gravité puis déplace l'entité en x, puis en y, en la recollant contre le décor solide.
 * (partie.c ligne 51) */
void       Entite_deplacer(Entite *entite, Niveau *niveau);

/* Renvoie 1 si les deux rectangles se chevauchent, 0 sinon. (partie.c ligne 26) */
unsigned int Entite_touche(Entite *premiere, Entite *seconde);

#endif
