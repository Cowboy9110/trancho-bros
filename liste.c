#include "liste.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool Liste_creer(Liste *liste, int capacite, size_t elementTaille,
                 void (*elementFree)(void *), void (*elementPrint)(void *))
{
    liste->taille = 0;
    liste->capacite = capacite;
    liste->elementTaille = elementTaille;
    liste->elementFree = elementFree;
    liste->elementPrint = elementPrint;

    liste->data = malloc(capacite * elementTaille);
    if (liste->data == NULL) {
        fprintf(stderr, "Liste_creer : pas assez de memoire.\n");
        return false;
    }
    return true;
}

void *Liste_element(Liste *liste, int indice)
{
    char *debut = liste->data;
    return debut + indice * liste->elementTaille;
}

static bool agrandir(Liste *liste)
{
    int nouvelleCapacite = liste->capacite * 2 + 10;
    void *nouvelleMemoire = realloc(liste->data, nouvelleCapacite * liste->elementTaille);
    if (nouvelleMemoire == NULL) {
        fprintf(stderr, "Liste_ajouter : pas assez de memoire.\n");
        return false;
    }
    liste->data = nouvelleMemoire;
    liste->capacite = nouvelleCapacite;
    return true;
}

bool Liste_ajouter(Liste *liste, void *element)
{
    bool listePleine = liste->taille >= liste->capacite;
    if (listePleine && !agrandir(liste)) {
        return false;
    }

    void *premierePlaceLibre = Liste_element(liste, liste->taille);
    memcpy(premierePlaceLibre, element, liste->elementTaille);
    liste->taille++;
    return true;
}

void Liste_vider(Liste *liste)
{
    if (liste->elementFree != NULL) {
        for (int i = 0; i < liste->taille; i++) {
            liste->elementFree(Liste_element(liste, i));
        }
    }
    liste->taille = 0;
}

void Liste_afficher(Liste *liste)
{
    printf("[");
    for (int i = 0; i < liste->taille; i++) {
        if (i > 0) {
            printf(", ");
        }
        if (liste->elementPrint != NULL) {
            liste->elementPrint(Liste_element(liste, i));
        } else {
            printf("?");
        }
    }
    printf("]\n");
}

void Liste_free(Liste *liste)
{
    Liste_vider(liste);
    free(liste->data);
    liste->data = NULL;
    liste->capacite = 0;
}
