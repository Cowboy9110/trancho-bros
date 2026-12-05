#include "editeur.h"
#include "graphique.h"

int main(void)
{
    Jeu jeu;
    Editeur editeur;

    if (!Graphique_ouvrir("Trancho Bros")) {
        return 1;
    }
    if (!Jeu_creer(&jeu)) {
        return 1;
    }
    Editeur_creer(&editeur);

    while (!jeu.quitter && !Entrees_fenetreFermee()) {
        Entrees_lire();
        Graphique_effacer(CIEL);

        if (jeu.etat == ETAT_EDITEUR) {
            Editeur_mettreAJour(&editeur, &jeu);
            Editeur_dessiner(&editeur);
        } else {
            Jeu_mettreAJour(&jeu);
            Jeu_dessiner(&jeu);
        }

        Graphique_afficher();
    }

    Jeu_free(&jeu);
    Graphique_fermer();
    return 0;
}
