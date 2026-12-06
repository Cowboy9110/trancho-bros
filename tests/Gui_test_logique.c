/* ##########################################################################
 * ##                                                                      ##
 * ##   GUILLAUME  ·  partie GAMEPLAY  (roadmap : étape 2, le jeu qui vit) ##
 * ##   Gui_test_logique.c · tests de la logique, sans fenêtre             ##
 * ##                                                                      ##
 * ########################################################################## */

/* ============================================================================
 * Gui_test_logique.c — Les TESTS du projet (make test).
 *
 * Principe d'un test : on fabrique une situation (un sol, un mur, un ennemi...),
 * on appelle les fonctions du jeu, puis on VÉRIFIE le résultat avec assert.
 *
 * COURS C : assert(condition) (dans <assert.h>)
 *   Si la condition est vraie, il ne se passe rien. Si elle est fausse, le
 *   programme s'arrête et affiche le fichier, la ligne et la condition ratée :
 *   on sait tout de suite quoi corriger.
 *
 * Ces tests n'ouvrent AUCUNE fenêtre : ils n'utilisent que la logique (liste,
 * niveau, plugins d'Imad + Gui_partie de Guillaume), pas graphique.c. C'est
 * possible parce que Gui_partie.c ne dépend ni de SDL ni du clavier.
 *
 * Compilation (voir la cible « test » du Makefile) :
 *   gcc -Wall -Wextra -Werror -std=c99 -o test_logique tests/Gui_test_logique.c
 *       liste.c niveau.c plugins.c Gui_partie.c
 *   puis ./test_logique, à lancer depuis la RACINE du projet (pour trouver
 *   plugins/ et tests/).
 * ========================================================================== */

#include <assert.h>            /* assert                                          */
#include <stdio.h>             /* printf                                          */
#include "../Gui_partie.h"     /* « .. » = le dossier parent : Gui_partie.h est à
                                  la racine, ce fichier est dans tests/            */

#define FICHIER_TEMPORAIRE "tests/tmp_niveau.txt"   /* niveau écrit puis relu par les tests */
#define LIGNE_DU_SOL       18                       /* le sol des niveaux de test (ligne 18) */
#define LIGNE_DES_PIEDS    17                       /* la ligne juste au-dessus : où l'on pose
                                                       le joueur, les pièces, les ennemis    */
#define DEUX_SECONDES      (2 * IMAGES_PAR_SECONDE) /* 120 images = 2 secondes de jeu        */

/* Aucune touche appuyée : les 4 champs de bits de Commandes à 0 (false vaut 0).
 * « static » : variable privée à ce fichier. */
static Commandes AUCUNE_COMMANDE = { false, false, false, false };

/* ----------------------------------------------------------------------------
 * creerNiveauPlat : une carte vide avec une ligne de sol (ligne 18) sur toute
 * la largeur. Base de la plupart des tests.
 * ------------------------------------------------------------------------- */
static void creerNiveauPlat(Niveau *niveau)
{
    Niveau_vider(niveau);                                        /* tout en '.'          */
    for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
        Niveau_poser(niveau, colonne, LIGNE_DU_SOL, TUILE_SOL); /* une tuile '#' par colonne */
    }
}

/* ----------------------------------------------------------------------------
 * chargerDansLaPartie : Partie_chargerNiveau lit un FICHIER. Pour lui donner
 * notre niveau de test, on l'écrit d'abord dans un fichier temporaire, puis
 * on le charge comme un vrai niveau (et on vérifie que les deux réussissent).
 * ------------------------------------------------------------------------- */
static void chargerDansLaPartie(Partie *partie, Niveau *niveau)
{
    assert(Niveau_sauvegarder(niveau, FICHIER_TEMPORAIRE));
    assert(Partie_chargerNiveau(partie, FICHIER_TEMPORAIRE));
}

/* ----------------------------------------------------------------------------
 * test_liste (code d'Imad) : la liste générique grandit, rend le bon élément,
 * se vide et libère sa mémoire.
 * ------------------------------------------------------------------------- */
static void test_liste(void)
{
    Liste liste;
    Liste_creer(&liste, sizeof(int));       /* une liste d'int                          */

    for (int i = 0; i < 25; i++) {          /* 25 ajouts : la liste doit s'agrandir      */
        assert(Liste_ajouter(&liste, &i));  /* (sa capacité de départ est 10)            */
    }
    assert(liste.taille == 25);

    int *dernier = Liste_element(&liste, 24);  /* adresse du 25e élément (indice 24)     */
    assert(*dernier == 24);                    /* *dernier = la valeur à cette adresse   */

    Liste_vider(&liste);
    assert(liste.taille == 0);
    Liste_free(&liste);
    assert(liste.data == NULL);             /* mémoire rendue, pointeur remis à NULL     */
    printf("OK liste\n");
}

/* ----------------------------------------------------------------------------
 * test_niveau (code d'Imad) : sauvegarder puis relire donne la même carte,
 * et Niveau_estSolide répond juste (sol, bloc, ciel, mur invisible à gauche).
 * ------------------------------------------------------------------------- */
static void test_niveau(void)
{
    Niveau niveau;
    Niveau relu;
    creerNiveauPlat(&niveau);
    Niveau_poser(&niveau, 5, 14, TUILE_BLOC);    /* un bloc en l'air en (5, 14) */

    /* Aller-retour fichier : chaque tuile relue doit être identique. */
    assert(Niveau_sauvegarder(&niveau, FICHIER_TEMPORAIRE));
    assert(Niveau_charger(&relu, FICHIER_TEMPORAIRE));
    for (int ligne = 0; ligne < NIVEAU_HAUTEUR; ligne++) {
        for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
            assert(Niveau_tuile(&relu, colonne, ligne) == Niveau_tuile(&niveau, colonne, ligne));
        }
    }

    assert(Niveau_estSolide(&relu, 5, LIGNE_DU_SOL));   /* le sol bloque                 */
    assert(Niveau_estSolide(&relu, 5, 14));             /* le bloc bloque                */
    assert(!Niveau_estSolide(&relu, 5, 0));             /* le ciel ne bloque pas         */
    assert(Niveau_estSolide(&relu, -1, 10));            /* à gauche de la carte : mur invisible */
    assert(!Niveau_charger(&relu, "fichier_qui_n_existe_pas.txt"));   /* fichier absent = échec */
    printf("OK niveau\n");
}

/* ----------------------------------------------------------------------------
 * test_plugins (code d'Imad) : les fichiers plugins se lisent, et un fichier
 * absent renvoie 0 sans planter.
 * ------------------------------------------------------------------------- */
static void test_plugins(void)
{
    TypeEnnemi types[MAX_TYPES_ENNEMIS];
    Skin skins[MAX_SKINS];
    assert(Plugins_chargerEnnemis(CHEMIN_ENNEMIS, types, MAX_TYPES_ENNEMIS) >= 1);
    assert(Plugins_chargerSkins(CHEMIN_SKINS, skins, MAX_SKINS) >= 1);
    assert(Plugins_chargerSkins("fichier_qui_n_existe_pas.txt", skins, MAX_SKINS) == 0);
    printf("OK plugins\n");
}

/* ----------------------------------------------------------------------------
 * test_gravite (GUILLAUME : Entite_deplacer) : une entité lâchée en l'air
 * (ligne 10) tombe et finit POSÉE pile sur le sol (ligne 18).
 * ------------------------------------------------------------------------- */
static void test_gravite(void)
{
    Niveau niveau;
    creerNiveauPlat(&niveau);
    Entite entite = Entite_creer(3, 10, LARGEUR_JOUEUR, HAUTEUR_JOUEUR);   /* en l'air */

    for (int image = 0; image < DEUX_SECONDES; image++) {   /* 2 secondes de chute */
        Entite_deplacer(&entite, &niveau);
    }
    assert(entite.auSol);                                              /* elle est posée    */
    assert(entite.y == LIGNE_DU_SOL * TAILLE_TUILE - HAUTEUR_JOUEUR);  /* pieds pile sur le sol :
                                                                          18 * 32 - 32 = 544 */
    printf("OK gravite\n");
}

/* ----------------------------------------------------------------------------
 * test_mur (GUILLAUME : Entite_deplacer) : une entité qui court vers un bloc
 * ne le traverse pas et s'arrête collée contre lui.
 * ------------------------------------------------------------------------- */
static void test_mur(void)
{
    Niveau niveau;
    creerNiveauPlat(&niveau);
    Niveau_poser(&niveau, 10, LIGNE_DES_PIEDS, TUILE_BLOC);            /* un mur en colonne 10 */
    Entite entite = Entite_creer(5, LIGNE_DES_PIEDS, LARGEUR_JOUEUR, HAUTEUR_JOUEUR);

    for (int image = 0; image < DEUX_SECONDES; image++) {
        entite.vitesseX = VITESSE_COURSE;   /* on pousse vers la droite à chaque image */
        Entite_deplacer(&entite, &niveau);
    }
    assert(entite.toucheMur);                               /* le mur est signalé          */
    assert(entite.x + entite.largeur == 10 * TAILLE_TUILE); /* bord droit pile au début du
                                                               mur (x = 320) : ni avant, ni dedans */
    printf("OK mur\n");
}

/* ----------------------------------------------------------------------------
 * test_partie (GUILLAUME : Partie_chargerNiveau + Partie_avancer) :
 *   1. le chargement transforme 'C' et '1' en objets et vide leur case ;
 *   2. passer sur une pièce la ramasse (+100) ;
 *   3. tomber sur un ennemi l'écrase, fait rebondir, ne coûte pas de vie ;
 *   4. toucher un ennemi de côté coûte une vie ;
 *   5. tomber dans un trou coûte une vie ;
 *   6. à 0 vie : PARTIE_PERDUE.
 * ------------------------------------------------------------------------- */
static void test_partie(void)
{
    Partie partie;
    Niveau niveau;
    Partie_creer(&partie);
    assert(partie.nbTypes >= 1);                 /* au moins un type d'ennemi lu */

    /* 1. Un niveau plat avec un départ, une pièce et un ennemi de type '1'. */
    creerNiveauPlat(&niveau);
    Niveau_poser(&niveau, 2, LIGNE_DES_PIEDS, TUILE_DEPART);
    Niveau_poser(&niveau, 4, LIGNE_DES_PIEDS, TUILE_PIECE);
    Niveau_poser(&niveau, 20, LIGNE_DES_PIEDS, TUILE_ENNEMI_1);
    chargerDansLaPartie(&partie, &niveau);
    assert(partie.pieces.taille == 1);           /* la pièce est dans la liste    */
    assert(partie.ennemis.taille == 1);          /* l'ennemi aussi                */
    assert(Niveau_tuile(&partie.niveau, 20, LIGNE_DES_PIEDS) == TUILE_VIDE);   /* sa case est vidée */

    /* 2. On place le joueur sur la pièce, puis une image de jeu. */
    Piece *piece = Liste_element(&partie.pieces, 0);
    partie.joueur.x = piece->corps.x;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_EN_COURS);
    assert(piece->prise);
    assert(partie.piecesRamassees == 1);
    assert(partie.score == POINTS_PIECE);

    /* 3. Écrasement : le joueur juste au-dessus de l'ennemi (2 px), en train
     *    de descendre (vitesseY = 5 > 0). */
    Ennemi *ennemi = Liste_element(&partie.ennemis, 0);
    partie.joueur.x = ennemi->corps.x;
    partie.joueur.y = ennemi->corps.y - HAUTEUR_JOUEUR - 2;
    partie.joueur.vitesseY = 5;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_EN_COURS);
    assert(!ennemi->vivant);                     /* écrasé (1 pv)                 */
    assert(partie.joueur.vitesseY < 0);          /* le joueur rebondit vers le haut */
    assert(partie.vies == VIES_DEPART);          /* aucune vie perdue             */

    /* 4. Contact de côté : on ranime l'ennemi et on met le joueur EXACTEMENT
     *    à sa place (copie de la struct) : ils se chevauchent sans que le
     *    joueur arrive par le dessus. */
    ennemi->vivant = true;
    partie.joueur = ennemi->corps;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_VIE_PERDUE);
    assert(partie.vies == VIES_DEPART - 1);

    /* 5. Trou : le joueur sous le bas de l'écran. */
    partie.joueur.y = HAUTEUR_ECRAN + 10;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_VIE_PERDUE);
    assert(partie.vies == VIES_DEPART - 2);

    /* 6. Encore un trou : c'était la dernière vie. */
    partie.joueur.y = HAUTEUR_ECRAN + 10;
    assert(Partie_avancer(&partie, AUCUNE_COMMANDE) == PARTIE_PERDUE);

    Partie_free(&partie);                        /* on rend la mémoire des listes */
    printf("OK partie\n");
}

/* ----------------------------------------------------------------------------
 * test_partie_complete_sans_ecran (GUILLAUME) : on fait JOUER une partie
 * entière sans fenêtre. Le joueur court vers la droite en sautant sans arrêt ;
 * il doit franchir un bloc (colonne 12) et atteindre le drapeau (colonne 30)
 * en moins de 10 secondes de jeu.
 * C'est la preuve que la logique fonctionne sans l'affichage de Mohamed.
 * ------------------------------------------------------------------------- */
static void test_partie_complete_sans_ecran(void)
{
    Partie partie;
    Niveau niveau;
    Commandes commandes = { false, true, true, true };   /* gauche 0, droite 1, saut 1, courir 1 */
    Partie_creer(&partie);

    creerNiveauPlat(&niveau);
    Niveau_poser(&niveau, 2, LIGNE_DES_PIEDS, TUILE_DEPART);
    Niveau_poser(&niveau, 12, LIGNE_DES_PIEDS, TUILE_BLOC);      /* obstacle à sauter */
    Niveau_poser(&niveau, 30, LIGNE_DES_PIEDS, TUILE_DRAPEAU);   /* l'arrivée         */
    chargerDansLaPartie(&partie, &niveau);

    /* La boucle du jeu, sans dessin : une image après l'autre, jusqu'à ce que
     * la partie ne soit plus « en cours » (ou 10 secondes au maximum, pour ne
     * jamais boucler à l'infini si le jeu est cassé). */
    EtatPartie etat = PARTIE_EN_COURS;
    int image = 0;
    while (etat == PARTIE_EN_COURS && image < 10 * IMAGES_PAR_SECONDE) {
        etat = Partie_avancer(&partie, commandes);
        image++;
    }
    assert(etat == PARTIE_GAGNEE);   /* il a atteint le drapeau */

    Partie_free(&partie);
    printf("OK partie complete sans ecran\n");
}

/* main : lance les tests un par un. Le premier assert raté arrête tout. */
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
