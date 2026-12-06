/* ##########################################################################
 * ##                                                                      ##
 * ##   GUILLAUME  ·  partie GAMEPLAY  (roadmap : étape 2, le jeu qui vit) ##
 * ##   test_logique.c · tests de la logique, sans fenêtre                 ##
 * ##                                                                      ##
 * ########################################################################## */

#include <assert.h>
#include <stdio.h>
#include "../partie.h"

#define FICHIER_TEMPORAIRE "tests/tmp_niveau.txt"
#define LIGNE_DU_SOL       18
#define LIGNE_DES_PIEDS    17
#define DEUX_SECONDES      (2 * IMAGES_PAR_SECONDE)

static void creerNiveauPlat(Niveau *niveau)
{
    Niveau_vider(niveau);
    for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
        Niveau_poser(niveau, colonne, LIGNE_DU_SOL, TUILE_SOL);
    }
}

static void test_liste(void)
{
    Liste liste;
    Liste_creer(&liste, sizeof(int));

    for (int i = 0; i < 25; i++) {
        assert(Liste_ajouter(&liste, &i));
    }
    assert(liste.taille == 25);

    int *dernier = Liste_element(&liste, 24);
    assert(*dernier == 24);

    Liste_vider(&liste);
    assert(liste.taille == 0);
    Liste_free(&liste);
    assert(liste.data == NULL);
    printf("OK liste\n");
}

static void test_niveau(void)
{
    Niveau niveau;
    Niveau relu;
    creerNiveauPlat(&niveau);
    Niveau_poser(&niveau, 5, 14, TUILE_BLOC);

    assert(Niveau_sauvegarder(&niveau, FICHIER_TEMPORAIRE));
    assert(Niveau_charger(&relu, FICHIER_TEMPORAIRE));
    for (int ligne = 0; ligne < NIVEAU_HAUTEUR; ligne++) {
        for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
            assert(Niveau_tuile(&relu, colonne, ligne) == Niveau_tuile(&niveau, colonne, ligne));
        }
    }

    assert(Niveau_estSolide(&relu, 5, LIGNE_DU_SOL));
    assert(Niveau_estSolide(&relu, 5, 14));
    assert(!Niveau_estSolide(&relu, 5, 0));
    assert(Niveau_estSolide(&relu, -1, 10));
    assert(!Niveau_charger(&relu, "fichier_qui_n_existe_pas.txt"));
    printf("OK niveau\n");
}

static void test_plugins(void)
{
    TypeEnnemi types[MAX_TYPES_ENNEMIS];
    Skin skins[MAX_SKINS];
    assert(Plugins_chargerEnnemis(CHEMIN_ENNEMIS, types, MAX_TYPES_ENNEMIS) >= 1);
    assert(Plugins_chargerSkins(CHEMIN_SKINS, skins, MAX_SKINS) >= 1);
    assert(Plugins_chargerSkins("fichier_qui_n_existe_pas.txt", skins, MAX_SKINS) == 0);
    printf("OK plugins\n");
}

static void test_gravite(void)
{
    Niveau niveau;
    creerNiveauPlat(&niveau);
    Entite entite = Entite_creer(3, 10, LARGEUR_JOUEUR, HAUTEUR_JOUEUR);

    for (int image = 0; image < DEUX_SECONDES; image++) {
        Entite_deplacer(&entite, &niveau);
    }
    assert(entite.auSol);
    assert(entite.y == LIGNE_DU_SOL * TAILLE_TUILE - HAUTEUR_JOUEUR);
    printf("OK gravite\n");
}

static void test_mur(void)
{
    Niveau niveau;
    creerNiveauPlat(&niveau);
    Niveau_poser(&niveau, 10, LIGNE_DES_PIEDS, TUILE_BLOC);
    Entite entite = Entite_creer(5, LIGNE_DES_PIEDS, LARGEUR_JOUEUR, HAUTEUR_JOUEUR);

    for (int image = 0; image < DEUX_SECONDES; image++) {
        entite.vitesseX = VITESSE_COURSE;
        Entite_deplacer(&entite, &niveau);
    }
    assert(entite.toucheMur);
    assert(entite.x + entite.largeur == 10 * TAILLE_TUILE);
    printf("OK mur\n");
}

int main(void)
{
    test_liste();
    test_niveau();
    test_plugins();
    test_gravite();
    test_mur();
    printf("Tous les tests passent.\n");
    return 0;
}
