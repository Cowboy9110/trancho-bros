/* Une liste qui grandit toute seule (on s'en sert pour les ennemis et les pièces). */

#ifndef LISTE_H
#define LISTE_H

#include <stdbool.h>

typedef struct {
    void *data;          /* la mémoire où sont rangés les éléments */
    int   taille;        /* combien d'éléments il y a dedans */
    int   capacite;      /* combien il pourrait en tenir avant d'agrandir */
    int   elementTaille; /* taille d'un élément en octets */
} Liste;

void  Liste_creer(Liste *liste, int elementTaille);  /* liste vide, ex. Liste_creer(&l, sizeof(Ennemi)) */
bool  Liste_ajouter(Liste *liste, void *element);    /* ajoute une copie à la fin, false si plus de mémoire */
void *Liste_element(Liste *liste, int indice);       /* pointeur vers l'élément (indice non vérifié !) */
void  Liste_vider(Liste *liste);                     /* enlève tout mais garde la mémoire */
void  Liste_free(Liste *liste);                      /* libère la mémoire, à faire à la fin */

#endif
