/* L'éditeur de niveaux (touche E dans le menu).
 * Clic sur le bandeau = choisir une tuile, clic gauche = poser, clic droit = effacer,
 * flèches = défiler, Entrée = sauvegarder et tester, Échap = menu. */

#ifndef EDITEUR_H
#define EDITEUR_H

#include "jeu.h"

typedef struct {
    Niveau niveau;                    /* la carte qu'on est en train de modifier */
    char   tuileChoisie;              /* la tuile sélectionnée dans la palette */
    int    cameraX;                   /* décalage de l'écran sur la carte, en pixels */
    char   message[TAILLE_MESSAGE];   /* message d'erreur (ex. "IL FAUT UN DEPART")... */
    int    messageImages;             /* ...et combien d'images il reste à l'afficher */
} Editeur;

void Editeur_creer(Editeur *editeur);                    /* reprend niveaux/edition.txt s'il existe, sinon carte vide */
void Editeur_mettreAJour(Editeur *editeur, Jeu *jeu);    /* une image de logique ; change jeu->etat pour tester ou quitter */
void Editeur_dessiner(Editeur *editeur);

#endif
