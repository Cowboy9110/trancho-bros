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

static Commandes AUCUNE_COMMANDE = { false, false, false, false };

static void creerNiveauPlat(Niveau *niveau)
{
    Niveau_vider(niveau);
    for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
        Niveau_poser(niveau, colonne, LIGNE_DU_SOL, TUILE_SOL);
    }
}

static void chargerDansLaPartie(Partie *partie, Niveau *niveau)
{
    assert(Niveau_sauvegarder(niveau, FICHIER_TEMPORAIRE));
    assert(Partie_chargerNiveau(partie, FICHIER_TEMPORAIRE));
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

static void test_partie(void)
{
    Partie partie;
    Niveau niveau;
    Partie_creer(&partie);
    assert(partie.nbTypes >= 1);

    creerNiveauPlat(&niveau);
    Niveau_poser(&niveau, 2, LIGNE_DES_PIEDS, TUILE_DEPART);
    Niveau_poser(&niveau, 4, LIGNE_DES_PIEDS, TUILE_PIECE);
    Niveau_poser(&niveau, 20, LIGNE_DES_PIEDS, TUILE_ENNEMI_1);
    chargerDansLaPartie(&partie, &niveau);
    assert(partie.pieces.taille == 1);
    assert(partie.ennemis.taille == 1);
    assert(Niveau_tuile(&partie.niveau, 20, LIGNE_DES_PIEDS) == TUILE_VIDE);

    Piece *piece = Liste_element(&partie.pieces, 0);
    partie.joueur.x = piece->corps.x;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_EN_COURS);
    assert(piece->prise);
    assert(partie.piecesRamassees == 1);
    assert(partie.score == POINTS_PIECE);

    Ennemi *ennemi = Liste_element(&partie.ennemis, 0);
    partie.joueur.x = ennemi->corps.x;
    partie.joueur.y = ennemi->corps.y - HAUTEUR_JOUEUR - 2;
    partie.joueur.vitesseY = 5;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_EN_COURS);
    assert(!ennemi->vivant);
    assert(partie.joueur.vitesseY < 0);
    assert(partie.vies == VIES_DEPART);

    ennemi->vivant = true;
    partie.joueur = ennemi->corps;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_VIE_PERDUE);
    assert(partie.vies == VIES_DEPART - 1);

    partie.joueur.y = HAUTEUR_ECRAN + 10;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_VIE_PERDUE);
    assert(partie.vies == VIES_DEPART - 2);

    partie.joueur.y = HAUTEUR_ECRAN + 10;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_PERDUE);

    Partie_free(&partie);
    printf("OK partie\n");
}

static void test_partie_complete_sans_ecran(void)
{
    Partie partie;
    Niveau niveau;
    Commandes commandes = { false, true, true, true };
    Partie_creer(&partie);

    creerNiveauPlat(&niveau);
    Niveau_poser(&niveau, 2, LIGNE_DES_PIEDS, TUILE_DEPART);
    Niveau_poser(&niveau, 12, LIGNE_DES_PIEDS, TUILE_BLOC);
    Niveau_poser(&niveau, 30, LIGNE_DES_PIEDS, TUILE_DRAPEAU);
    chargerDansLaPartie(&partie, &niveau);

    EtatPartie etat = PARTIE_EN_COURS;
    int image = 0;
    while (etat == PARTIE_EN_COURS && image < 10 * IMAGES_PAR_SECONDE) {
        etat = Partie_avancer(&partie, commandes);
        image++;
    }
    assert(etat == PARTIE_GAGNEE);

    Partie_free(&partie);
    printf("OK partie complete sans ecran\n");
}

int main(void)
{
    test_liste();
    test_niveau();
    test_plugins();
    test_gravite();
    test_mur();
    test_partie();
    test_partie_complete_sans_ecran();
    printf("Tous les tests passent.\n");
    return 0;
}
