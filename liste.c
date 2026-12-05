#include "liste.h"
#include <stdlib.h>
#include <string.h>

void Liste_creer(Liste *liste, int elementTaille)
{
    liste->data = NULL;
    liste->taille = 0;
    liste->capacite = 0;
    liste->elementTaille = elementTaille;
}

void *Liste_element(Liste *liste, int indice)
{
    char *debut = liste->data;
    return debut + indice * liste->elementTaille;
}

bool Liste_ajouter(Liste *liste, void *element)
{
    if (liste->taille == liste->capacite) {
        int nouvelleCapacite = liste->capacite * 2 + 10;
        void *nouvelleMemoire = realloc(liste->data, nouvelleCapacite * liste->elementTaille);
        if (nouvelleMemoire == NULL) {
            return false;
        }
        liste->data = nouvelleMemoire;
        liste->capacite = nouvelleCapacite;
    }

    memcpy(Liste_element(liste, liste->taille), element, liste->elementTaille);
    liste->taille++;
    return true;
}

void Liste_vider(Liste *liste)
{
    liste->taille = 0;
}

void Liste_free(Liste *liste)
{
    free(liste->data);
    liste->data = NULL;
    liste->taille = 0;
    liste->capacite = 0;
}
