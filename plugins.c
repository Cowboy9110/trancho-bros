#include "plugins.h"
#include <stdio.h>

int Plugins_chargerEnnemis(const char *chemin, TypeEnnemi types[], int maximum)
{
    FILE *fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        return 0;
    }

    int nombre = 0;
    while (nombre < maximum) {
        TypeEnnemi *type = &types[nombre];
        int valeursLues = fscanf(fichier, "%31s %d %d %d %d %d %d %d %d",
                                 type->nom, &type->pv, &type->vitesse,
                                 &type->largeur, &type->hauteur, &type->points,
                                 &type->couleur.rouge, &type->couleur.vert, &type->couleur.bleu);
        if (valeursLues != 9) {
            if (valeursLues != EOF) {
                fprintf(stderr, "%s : l'ennemi numero %d est mal ecrit, la suite du fichier est ignoree.\n",
                        chemin, nombre + 1);
            }
            break;
        }
        nombre++;
    }

    fclose(fichier);
    return nombre;
}

int Plugins_chargerSkins(const char *chemin, Skin skins[], int maximum)
{
    FILE *fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        return 0;
    }

    int nombre = 0;
    while (nombre < maximum) {
        Skin *skin = &skins[nombre];
        int valeursLues = fscanf(fichier, "%31s %d %d %d",
                                 skin->nom,
                                 &skin->couleur.rouge, &skin->couleur.vert, &skin->couleur.bleu);
        if (valeursLues != 4) {
            if (valeursLues != EOF) {
                fprintf(stderr, "%s : le skin numero %d est mal ecrit, la suite du fichier est ignoree.\n",
                        chemin, nombre + 1);
            }
            break;
        }
        nombre++;
    }

    fclose(fichier);
    return nombre;
}
