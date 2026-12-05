#ifndef LISTE_H
#define LISTE_H

#include <stdbool.h>

typedef struct {
    void *data;
    int   taille;
    int   capacite;
    int   elementTaille;
} Liste;

void  Liste_creer(Liste *liste, int elementTaille);
bool  Liste_ajouter(Liste *liste, void *element);
void *Liste_element(Liste *liste, int indice);
void  Liste_vider(Liste *liste);
void  Liste_free(Liste *liste);

#endif
