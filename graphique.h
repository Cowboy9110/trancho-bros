/* Le seul fichier qui parle à SDL2 : fenêtre, dessin, clavier, souris.
 * Les autres modules passent par ici et ne connaissent pas SDL. */

#ifndef GRAPHIQUE_H
#define GRAPHIQUE_H

#include "config.h"

typedef enum {
    TOUCHE_GAUCHE,
    TOUCHE_DROITE,
    TOUCHE_SAUT,     /* Espace ou flèche haut */
    TOUCHE_COURSE,   /* Shift */
    TOUCHE_ENTREE,
    TOUCHE_ECHAP,
    TOUCHE_TAB,
    TOUCHE_E,
    NB_TOUCHES
} Touche;

/* La fenêtre et le dessin */
bool Graphique_ouvrir(const char *titre);
void Graphique_fermer(void);
void Graphique_effacer(Couleur couleur);   /* début d'image : on remplit l'écran d'une couleur */
void Graphique_afficher(void);             /* fin d'image : on montre le dessin (et on attend ~1/60 s) */
void Graphique_rectangle(int x, int y, int largeur, int hauteur, Couleur couleur);

/* Le texte : zoom = taille des lettres. La police ne connaît que A-Z, 0-9, : - ! # et l'espace
 * (le reste, comme les accents ou _, s'affiche en blanc). */
void Graphique_texte(const char *texte, int x, int y, int zoom, Couleur couleur);
void Graphique_texteCentre(const char *texte, int y, int zoom, Couleur couleur);

/* Les entrées */
void Entrees_lire(void);                        /* à appeler une fois au début de chaque image */
bool Entrees_fenetreFermee(void);               /* true si on a cliqué sur la croix */
bool Entrees_toucheEnfoncee(Touche touche);     /* true tant que la touche est tenue (marcher, courir) */
bool Entrees_toucheAppuyee(Touche touche);      /* true une seule image, quand on vient d'appuyer (menus) */
int  Entrees_sourisX(void);                     /* peut être négatif si la souris sort de la fenêtre */
int  Entrees_sourisY(void);
bool Entrees_clicGauche(void);
bool Entrees_clicDroit(void);

#endif
