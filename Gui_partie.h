/* ##########################################################################
 * ##                                                                      ##
 * ##   GUILLAUME  ·  partie GAMEPLAY  (roadmap : étape 2, le jeu qui vit) ##
 * ##   Gui_partie.h · types et prototypes du gameplay                     ##
 * ##                                                                      ##
 * ########################################################################## */

/* ============================================================================
 * Gui_partie.h — LE GAMEPLAY : entités, physique, collisions, ennemis, pièces,
 * vies, drapeau. Le code des fonctions est dans Gui_partie.c.
 *
 * COURS C : un .h ANNONCE (types, prototypes), un .c RÉALISE (le code).
 *   Les autres fichiers font #include "Gui_partie.h" pour pouvoir utiliser
 *   nos types et nos fonctions : jeu.h (Mohamed) et tests/Gui_test_logique.c.
 *
 * Ce module ne dessine rien et ne lit pas le clavier : il reçoit des
 * Commandes, fait avancer le jeu d'UNE image, et renvoie ce qui s'est passé.
 * jeu.c (Mohamed) lit le clavier et dessine ; les tests
 * (tests/Gui_test_logique.c) peuvent donc faire jouer une partie complète
 * SANS fenêtre.
 *
 * Unités : positions en pixels, vitesses en pixels PAR IMAGE, tout en int.
 * L'axe y va vers le BAS : vitesseY < 0 = on monte, vitesseY > 0 = on tombe.
 *
 * SOMMAIRE DE Gui_partie.c (numéros de ligne)
 *   50  Entite_creer           80  Entite_touche        101  estDansLeDecor (privée)
 *  140  Entite_deplacer       205  Partie_creer         226  Partie_free
 *  237  Partie_remettreAZero  254  ajouterPiece (pr.)   270  ajouterEnnemi (privée)
 *  303  Partie_chargerNiveau  358  deplacerJoueur (pr.) 395  deplacerEnnemis (privée)
 *  422  ramasserPieces (pr.)  447  ecraserEnnemis (pr.) 480  joueurToucheUnEnnemi (pr.)
 *  497  joueurAuDrapeau (pr.) 519  Partie_avancer
 *  (« privée » = static : déclarée seulement dans Gui_partie.c, pas ici.)
 *  Attention : si tu ajoutes ou retires des lignes dans Gui_partie.c, mets à
 *  jour ces numéros.
 * ========================================================================== */

/* COURS C : la « garde ». Si un fichier inclut Gui_partie.h deux fois (par
 * exemple directement et via jeu.h), le compilateur le lirait deux fois et se
 * plaindrait de types définis en double. La première fois, PARTIE_H n'existe
 * pas : on le définit et on lit tout. La deuxième fois, on saute jusqu'au #endif. */
#ifndef PARTIE_H
#define PARTIE_H

#include "config.h"     /* constantes : tailles, vitesses, gravité, tuiles   */
#include "liste.h"      /* Liste (Imad) : pour ranger ennemis et pièces       */
#include "niveau.h"     /* Niveau (Imad) : la carte et Niveau_estSolide        */
#include "plugins.h"    /* TypeEnnemi (Imad) : les modèles d'ennemis           */

/* CHAMPS DE BITS : « unsigned int nom : 1; » = un champ qui n'occupe qu'UN bit
 * et ne vaut que 0 (faux) ou 1 (vrai). On s'en sert pour les oui/non.
 * Il faut « unsigned » : un « int nom : 1 » signé vaudrait 0 ou -1, et un test
 * comme  nom == 1  serait faux. On leur donne 1 (oui) ou 0 (non).
 * Le « : 1 » n'existe QUE dans une struct : les fonctions qui répondent oui/non
 * renvoient donc un simple unsigned int qui vaut 0 ou 1. */

/* COURS C : typedef struct { ... } Nom;  crée un nouveau TYPE appelé Nom, qui
 * regroupe plusieurs variables (les « champs »). On accède à un champ avec
 * un point (e.x) ou, à travers un pointeur, avec une flèche (p->x). */

/* Une ENTITÉ = tout rectangle qui existe dans le niveau : le joueur, un ennemi,
 * une pièce. C'est la brique de base de la physique.
 * (utilisée par Entite_creer l.50, Entite_touche l.80, estDansLeDecor l.101,
 *  Entite_deplacer l.140, deplacerJoueur l.358, ecraserEnnemis l.447 ;
 *  jeu.c : dessinerEntite ; tests : test_gravite, test_mur) */
typedef struct {
    int  x;          /* coin HAUT-GAUCHE du rectangle, en pixels dans le niveau  */
    int  y;
    int  vitesseX;   /* pixels par image : < 0 vers la gauche, > 0 vers la droite */
    int  vitesseY;   /* pixels par image : < 0 vers le haut,   > 0 vers le bas    */
    int  largeur;    /* taille du rectangle (boîte de collision), en pixels       */
    int  hauteur;
    unsigned int auSol : 1;      /* rempli par Entite_deplacer : 1 si posé sur une tuile        */
    unsigned int toucheMur : 1;  /* rempli par Entite_deplacer : 1 s'il vient de heurter un mur */
} Entite;

/* Un ennemi vivant dans le niveau. Ses caractéristiques (vitesse, pv de départ,
 * points, couleur) sont dans partie->types[type].
 * (utilisée par ajouterEnnemi l.270, deplacerEnnemis l.395, ecraserEnnemis l.447,
 *  joueurToucheUnEnnemi l.480 ; jeu.c : dessinerEnnemis ; tests : test_partie) */
typedef struct {
    Entite corps;      /* sa position, sa vitesse, sa taille                       */
    int    type;       /* indice dans partie->types (0 = 1re ligne de ennemis.txt) */
    int    pv;         /* points de vie restants (un boss en a plusieurs)          */
    int    direction;  /* -1 = va à gauche, +1 = va à droite (demi-tour au mur)    */
    unsigned int vivant : 1;  /* 0 une fois écrasé ou tombé dans un trou         */
} Ennemi;

/* Une pièce à ramasser. On ne la retire pas de la liste : on la marque prise.
 * (utilisée par ajouterPiece l.254, ramasserPieces l.422 ; jeu.c : dessinerPieces ;
 *  tests : test_partie) */
typedef struct {
    Entite corps;      /* un carré de TAILLE_PIECE (16 px) centré dans sa tuile    */
    unsigned int prise : 1;   /* 1 une fois ramassée (elle n'est plus dessinée)  */
} Piece;

/* Ce que le joueur demande pendant cette image (1 = touche appuyée).
 * C'est la frontière entre le clavier (jeu.c) et la logique (Gui_partie.c) :
 * grâce à elle, les tests peuvent « appuyer » sur des touches sans clavier.
 * (utilisée par Partie_avancer l.519, deplacerJoueur l.358 ;
 *  jeu.c : mettreAJourPartie la remplit ; tests : AUCUNE_COMMANDE) */
typedef struct {
    unsigned int gauche : 1;
    unsigned int droite : 1;
    unsigned int saut : 1;
    unsigned int courir : 1;
} Commandes;

/* Ce qui s'est passé pendant une image ; renvoyé par Partie_avancer.
 * COURS C : enum = des noms pour des entiers (PARTIE_EN_COURS vaut 0, puis 1, 2, 3).
 * (renvoyé par Partie_avancer l.519 ; jeu.c : mettreAJourPartie le lit) */
typedef enum {
    PARTIE_EN_COURS,     /* rien de spécial, on continue                          */
    PARTIE_VIE_PERDUE,   /* touché par un ennemi ou tombé : jeu.c relance le niveau */
    PARTIE_GAGNEE,       /* le joueur a atteint le drapeau                         */
    PARTIE_PERDUE        /* plus de vies : Game Over                               */
} EtatPartie;

/* Tout ce qu'il faut pour jouer un niveau.
 * (utilisée par toutes les fonctions Partie_* et par ajouterPiece, ajouterEnnemi,
 *  deplacerJoueur, deplacerEnnemis, ramasserPieces, ecraserEnnemis,
 *  joueurToucheUnEnnemi, joueurAuDrapeau ; jeu.h : le champ Jeu.partie) */
typedef struct {
    Niveau     niveau;                    /* la carte (pièces, ennemis et départ en sont retirés) */
    Entite     joueur;                    /* le joueur est une simple Entite                       */
    int        vies;                      /* vies restantes                                        */
    int        score;
    int        piecesRamassees;
    Liste      ennemis;                   /* Liste d'Ennemi                                        */
    Liste      pieces;                    /* Liste de Piece                                        */
    TypeEnnemi types[MAX_TYPES_ENNEMIS];  /* les modèles lus dans plugins/ennemis.txt              */
    int        nbTypes;                   /* combien de modèles ont été lus                        */
} Partie;

/* COURS C : ci-dessous, des PROTOTYPES : la première ligne de chaque fonction,
 * terminée par « ; ». Ils disent au compilateur « cette fonction existe, avec
 * ces paramètres » ; son code est dans Gui_partie.c à la ligne indiquée.
 * On passe des POINTEURS (Partie *partie) pour que la fonction modifie la vraie
 * struct de l'appelant, et pas une copie. */

/* --- La partie --------------------------------------------------------------- */

/* À appeler UNE fois au démarrage : charge les types d'ennemis (plugins),
 * crée les deux listes vides, puis Partie_remettreAZero.
 * (Gui_partie.c ligne 205 — appelée par Jeu_creer dans jeu.c) */
void       Partie_creer(Partie *partie);

/* À appeler à la fin : rend la mémoire des deux listes.
 * (Gui_partie.c ligne 226 — appelée par Jeu_free dans jeu.c) */
void       Partie_free(Partie *partie);

/* Nouvelle partie : vies = VIES_DEPART, score et pièces à 0.
 * (Ne touche pas au niveau : les vies sont gardées d'un niveau à l'autre.)
 * (Gui_partie.c ligne 237 — appelée par Partie_creer et Jeu_nouvellePartie) */
void       Partie_remettreAZero(Partie *partie);

/* Charge un fichier de niveau et le transforme en partie jouable :
 *   'P'       -> le joueur est placé là ;
 *   'C'       -> une Piece est ajoutée à la liste ;
 *   '1'..'9'  -> un Ennemi du type correspondant (ignoré si ce type n'existe pas) ;
 * puis ces cases deviennent TUILE_VIDE (les objets vivent dans les listes,
 * plus dans la grille). Renvoie 1 si OK, 0 si le fichier n'existe pas.
 * Aussi appelée pour recommencer le niveau après une vie perdue.
 * (Gui_partie.c ligne 303 — appelée par lancerNiveau dans jeu.c) */
unsigned int Partie_chargerNiveau(Partie *partie, const char *chemin);

/* Fait avancer le jeu d'UNE image, dans cet ordre :
 *   1. le joueur bouge selon les commandes (marche, course, saut) ;
 *   2. les ennemis vivants patrouillent (demi-tour contre un mur, meurent dans un trou) ;
 *   3. le joueur ramasse les pièces qu'il touche (+POINTS_PIECE) ;
 *   4. s'il tombe sur un ennemi (pieds dans les MARGE_ECRASEMENT px du haut et
 *      vitesseY > 0) : l'ennemi perd 1 pv (mort à 0, +ses points), le joueur rebondit ;
 *   5. s'il touche encore un ennemi ou tombe sous l'écran : vies-- ;
 *   6. s'il est dans la colonne du drapeau : gagné.
 * Renvoie un EtatPartie (voir plus haut).
 * (Gui_partie.c ligne 519 — appelée par mettreAJourPartie dans jeu.c) */
EtatPartie Partie_avancer(Partie *partie, Commandes commandes);

/* --- La physique d'une entité ------------------------------------------------ */

/* Fabrique une entité immobile de la taille donnée, centrée horizontalement dans
 * la tuile (colonne, ligne), les pieds posés sur le bas de cette tuile.
 * (Gui_partie.c ligne 50 — appelée par ajouterPiece, ajouterEnnemi, Partie_chargerNiveau) */
Entite     Entite_creer(int colonne, int ligne, int largeur, int hauteur);

/* Le cœur de la physique, appelé à chaque image pour le joueur et les ennemis :
 *   - ajoute la GRAVITE à vitesseY (plafonnée à VITESSE_CHUTE_MAX) ;
 *   - bouge en x ; si l'entité entre dans une tuile solide, la recolle contre le
 *     mur, met vitesseX à 0 et toucheMur à 1 ;
 *   - PUIS bouge en y ; si elle entre dans le sol, la pose dessus (auSol = 1),
 *     si elle cogne un plafond, la recolle dessous ; dans les deux cas vitesseY = 0.
 * Bouger un axe à la fois permet de savoir de quel côté on a touché.
 * (Gui_partie.c ligne 140 — appelée par deplacerJoueur et deplacerEnnemis) */
void       Entite_deplacer(Entite *entite, Niveau *niveau);

/* 1 si les deux rectangles se chevauchent, 0 sinon (test « AABB » : sur chaque axe,
 * chacun commence avant la fin de l'autre). Sert aux pièces et aux ennemis.
 * (Gui_partie.c ligne 80 — appelée par ramasserPieces, ecraserEnnemis, joueurToucheUnEnnemi) */
unsigned int Entite_touche(Entite *premiere, Entite *seconde);

#endif
