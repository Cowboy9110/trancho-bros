#include "plugins.h"
#include <stdio.h>

int Plugins_chargerEnnemis(const char *chemin, TypeEnnemi types[], int maximum)
{
    FILE *fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        return 0;
    }

    int nombre = 0;
    char ligne[256];
    while (nombre < maximum && fgets(ligne, sizeof(ligne), fichier) != NULL) {
        TypeEnnemi *type = &types[nombre];
        int valeursLues = sscanf(ligne, "%31s %d %f %d %d %d %d %d %d",
                                 type->nom, &type->pv, &type->vitesse,
                                 &type->largeur, &type->hauteur, &type->points,
                                 &type->couleur.rouge, &type->couleur.vert, &type->couleur.bleu);
        if (ligne[0] != '#' && valeursLues == 9) {
            nombre++;
        }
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
    char ligne[256];
    while (nombre < maximum && fgets(ligne, sizeof(ligne), fichier) != NULL) {
        Skin *skin = &skins[nombre];
        int valeursLues = sscanf(ligne, "%31s %d %d %d",
                                 skin->nom,
                                 &skin->couleur.rouge, &skin->couleur.vert, &skin->couleur.bleu);
        if (ligne[0] != '#' && valeursLues == 4) {
            nombre++;
        }
    }

    fclose(fichier);
    return nombre;
}
