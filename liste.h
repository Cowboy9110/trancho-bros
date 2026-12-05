#ifndef LISTE_H
#define LISTE_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    void  *data;
    int    taille;
    int    capacite;
    size_t elementTaille;
    void (*elementFree)(void *);
    void (*elementPrint)(void *);
} Liste;

bool  Liste_creer(Liste *liste, int capacite, size_t elementTaille,
                  void (*elementFree)(void *), void (*elementPrint)(void *));
bool  Liste_ajouter(Liste *liste, void *element);
void *Liste_element(Liste *liste, int indice);
void  Liste_vider(Liste *liste);
void  Liste_afficher(Liste *liste);
void  Liste_free(Liste *liste);

#endif
