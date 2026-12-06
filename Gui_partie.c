/* ##########################################################################
 * ##                                                                      ##
 * ##   GUILLAUME  ·  partie GAMEPLAY  (roadmap : étape 2, le jeu qui vit) ##
 * ##   Gui_partie.c · physique, collisions, ennemis, pièces, vies, drapeau ##
 * ##                                                                      ##
 * ########################################################################## */

/* ============================================================================
 * Gui_partie.c — Le CODE du gameplay (les types et prototypes sont dans
 * Gui_partie.h).
 *
 * PLAN DU FICHIER
 *   1. La physique d'une entité : Entite_creer, Entite_touche,
 *      estDansLeDecor, Entite_deplacer
 *   2. Créer / libérer / remettre à zéro une partie
 *   3. Charger un niveau : transformer les lettres de la carte en objets
 *   4. Une image de jeu : Partie_avancer et ses 6 petites fonctions
 *
 * À SAVOIR AVANT DE LIRE
 *   - Tout est en ENTIERS. Une vitesse = des pixels PAR IMAGE.
 *     La boucle tourne 60 fois par seconde : VITESSE_MARCHE = 3 => 180 px/s.
 *   - L'axe y va vers le BAS : y augmente quand on descend.
 *     Sauter = vitesseY NÉGATIVE ; tomber = vitesseY POSITIVE.
 *   - Une tuile fait TAILLE_TUILE = 32 px. Pixels -> tuile : diviser par 32
 *     (c'est Niveau_numeroTuile, écrite par Imad).
 *   - Les oui/non sont des unsigned int qui valent 0 (non) ou 1 (oui).
 *   - « static » devant une fonction = fonction PRIVÉE à ce fichier : elle
 *     n'est pas dans Gui_partie.h, jeu.c ne peut pas l'appeler.
 * ========================================================================== */

#include "Gui_partie.h"   /* nos types (Entite, Partie...) + config, liste, niveau, plugins */

/* Direction de départ d'un ennemi : -1 = il commence par aller à gauche.
 * Un #define avec un nom parlant vaut mieux qu'un -1 tout seul dans le code. */
#define VERS_LA_GAUCHE (-1)


/* ============================================================================
 * 1. LA PHYSIQUE D'UNE ENTITÉ
 * ========================================================================== */

/* ----------------------------------------------------------------------------
 * Entite_creer : fabrique une entité IMMOBILE posée dans la tuile (colonne, ligne).
 *   - centrée horizontalement dans la tuile ;
 *   - les pieds posés sur le BAS de la tuile.
 * Appelée par : ajouterPiece, ajouterEnnemi, Partie_chargerNiveau (le joueur),
 *               et les tests.
 * Elle RENVOIE une Entite (une copie de la struct), pas un pointeur.
 * ------------------------------------------------------------------------- */
Entite Entite_creer(int colonne, int ligne, int largeur, int hauteur)
{
    Entite entite;   /* variable locale : une struct toute neuve sur la pile */

    /* x : début de la tuile (colonne * 32) + la moitié de la place qui reste.
     * Ex. joueur de 24 px dans une tuile de 32 : (32 - 24) / 2 = 4 px de marge
     * à gauche et 4 à droite => il est centré. */
    entite.x = colonne * TAILLE_TUILE + (TAILLE_TUILE - largeur) / 2;

    /* y : le BAS de la tuile est à (ligne + 1) * 32. Comme (x, y) est le coin
     * HAUT-gauche, on remonte de la hauteur de l'entité pour que ses pieds
     * touchent le bas de la tuile. */
    entite.y = (ligne + 1) * TAILLE_TUILE - hauteur;

    entite.vitesseX = 0;      /* immobile au départ                        */
    entite.vitesseY = 0;
    entite.largeur = largeur; /* taille de sa boîte de collision           */
    entite.hauteur = hauteur;
    entite.auSol = 0;         /* champs de bits : 0 = non                   */
    entite.toucheMur = 0;     /* (Entite_deplacer les remplira)             */
    return entite;            /* on renvoie une COPIE de la struct          */
}

/* ----------------------------------------------------------------------------
 * Entite_touche : les deux rectangles se chevauchent-ils ? (1 = oui, 0 = non)
 * C'est le test « AABB » (rectangles alignés sur les axes) : deux rectangles
 * se chevauchent si, sur l'axe x ET sur l'axe y, chacun commence AVANT la fin
 * de l'autre.
 * Appelée par : ramasserPieces, ecraserEnnemis, joueurToucheUnEnnemi.
 * ------------------------------------------------------------------------- */
unsigned int Entite_touche(Entite *premiere, Entite *seconde)
{
    /* premiere->x  veut dire  (*premiere).x : le champ x de la struct pointée.
     * Les 4 conditions sont reliées par && (ET) : il faut les 4 à la fois.
     * Les < sont STRICTS : deux rectangles collés bord à bord ne se touchent pas.
     * Une comparaison en C vaut 1 si elle est vraie, 0 sinon : on renvoie donc
     * directement le résultat. */
    return premiere->x < seconde->x + seconde->largeur    /* 1 commence avant la fin de 2 (en x) */
        && seconde->x < premiere->x + premiere->largeur   /* 2 commence avant la fin de 1 (en x) */
        && premiere->y < seconde->y + seconde->hauteur    /* idem en y                           */
        && seconde->y < premiere->y + premiere->hauteur;
}

/* ----------------------------------------------------------------------------
 * estDansLeDecor (PRIVÉE) : le rectangle de l'entité recouvre-t-il au moins
 * une tuile SOLIDE (sol, brique, bloc, ou bord gauche/droit du niveau) ?
 * Principe : on calcule les tuiles recouvertes par le rectangle (de la colonne
 * de gauche à celle de droite, de la ligne du haut à celle du bas), puis on
 * demande à Imad (Niveau_estSolide) si l'une d'elles est solide.
 * Appelée par : Entite_deplacer (deux fois : après le mouvement en x, puis en y).
 * ------------------------------------------------------------------------- */
static unsigned int estDansLeDecor(Entite *entite, Niveau *niveau)
{
    /* Le « - 1 » : un rectangle de 24 px qui commence en x = 0 occupe les pixels
     * 0 à 23, pas 24. Sans le - 1, un bord posé pile sur la limite d'une tuile
     * compterait la tuile voisine. */
    int colonneGauche = Niveau_numeroTuile(entite->x);                       /* tuile du bord gauche */
    int colonneDroite = Niveau_numeroTuile(entite->x + entite->largeur - 1); /* tuile du bord droit  */
    int ligneHaut = Niveau_numeroTuile(entite->y);                           /* tuile du haut        */
    int ligneBas = Niveau_numeroTuile(entite->y + entite->hauteur - 1);      /* tuile des pieds      */

    /* Double boucle : on passe sur TOUTES les tuiles recouvertes (en général
     * 1 à 4 tuiles, car l'entité est à peu près de la taille d'une tuile). */
    for (int ligne = ligneHaut; ligne <= ligneBas; ligne++) {
        for (int colonne = colonneGauche; colonne <= colonneDroite; colonne++) {
            if (Niveau_estSolide(niveau, colonne, ligne)) {   /* fonction d'Imad (niveau.c) */
                return 1;   /* une seule tuile solide suffit : on arrête tout de suite */
            }
        }
    }
    return 0;   /* aucune tuile solide : l'entité est dans le vide */
}

/* ----------------------------------------------------------------------------
 * Entite_deplacer : LE CŒUR DE LA PHYSIQUE, appelé à chaque image pour le
 * joueur et pour chaque ennemi.
 *
 * MÉTHODE « UN AXE À LA FOIS » :
 *   0. la gravité accélère la chute (vitesseY augmente) ;
 *   1. on bouge en x ; si on est rentré dans un mur, on se recolle contre lui ;
 *   2. PUIS on bouge en y ; si on est rentré dans le sol (en tombant) ou dans
 *      un plafond (en montant), on se recolle contre lui.
 * Faire les deux axes séparément permet de savoir DE QUEL CÔTÉ on a touché,
 * donc de recaler l'entité du bon côté (c'est la question classique à l'oral).
 *
 * Elle remplit aussi toucheMur et auSol, que les autres fonctions lisent :
 *   - toucheMur : deplacerEnnemis s'en sert pour faire demi-tour ;
 *   - auSol     : deplacerJoueur s'en sert pour autoriser le saut.
 * Appelée par : deplacerJoueur, deplacerEnnemis, et les tests.
 * ------------------------------------------------------------------------- */
void Entite_deplacer(Entite *entite, Niveau *niveau)
{
    /* --- 0. Gravité -----------------------------------------------------------
     * À chaque image, on ajoute GRAVITE (1) à la vitesse verticale : la chute
     * accélère. Un saut (vitesseY = -16) ralentit donc petit à petit, s'arrête,
     * puis redescend : ça fait une belle courbe. */
    entite->vitesseY += GRAVITE;
    /* On plafonne la vitesse de chute : à 12 px par image au plus, on avance
     * toujours de MOINS d'une tuile (32 px) par image, donc on ne peut jamais
     * « sauter par-dessus » le sol et passer à travers. */
    if (entite->vitesseY > VITESSE_CHUTE_MAX) {
        entite->vitesseY = VITESSE_CHUTE_MAX;
    }

    /* --- 1. Axe horizontal ------------------------------------------------------ */
    entite->toucheMur = 0;            /* on part du principe qu'on ne touche rien     */
    entite->x += entite->vitesseX;    /* on avance de vitesseX pixels                  */
    if (estDansLeDecor(entite, niveau)) {   /* oups, on est rentré dans un mur        */
        if (entite->vitesseX > 0) {
            /* On allait vers la DROITE : le mur est la tuile où se trouve notre
             * bord droit. On place notre bord droit pile au début de cette tuile :
             * x = début du mur - notre largeur. */
            int colonneDuMur = Niveau_numeroTuile(entite->x + entite->largeur - 1);
            entite->x = colonneDuMur * TAILLE_TUILE - entite->largeur;
        } else {
            /* On allait vers la GAUCHE : le mur est la tuile de notre bord gauche.
             * On place notre bord gauche juste APRÈS cette tuile (sa fin). */
            int colonneDuMur = Niveau_numeroTuile(entite->x);
            entite->x = (colonneDuMur + 1) * TAILLE_TUILE;
        }
        entite->vitesseX = 0;     /* contre un mur, on s'arrête                     */
        entite->toucheMur = 1;    /* et on le signale (les ennemis feront demi-tour) */
    }

    /* --- 2. Axe vertical (même principe, APRÈS l'axe x) ----------------------- */
    entite->auSol = 0;                /* remis à 0 à CHAQUE image : sans ça, auSol
                                         resterait à 1 en plein vol et on pourrait
                                         sauter dans le vide                         */
    entite->y += entite->vitesseY;    /* on monte (vitesseY < 0) ou on tombe (> 0)   */
    if (estDansLeDecor(entite, niveau)) {
        if (entite->vitesseY > 0) {
            /* On TOMBAIT : on est rentré dans le sol. On pose nos pieds pile sur
             * le haut de la tuile du sol : y = haut du sol - notre hauteur. */
            int ligneDuSol = Niveau_numeroTuile(entite->y + entite->hauteur - 1);
            entite->y = ligneDuSol * TAILLE_TUILE - entite->hauteur;
            entite->auSol = 1;   /* posé : le joueur a le droit de sauter */
        } else {
            /* On MONTAIT : on a cogné un plafond. On place notre tête juste
             * sous la tuile du plafond. */
            int ligneDuPlafond = Niveau_numeroTuile(entite->y);
            entite->y = (ligneDuPlafond + 1) * TAILLE_TUILE;
        }
        entite->vitesseY = 0;   /* sol ou plafond : la vitesse verticale s'annule */
    }
}


/* ============================================================================
 * 2. CRÉER, LIBÉRER, REMETTRE À ZÉRO UNE PARTIE
 * ========================================================================== */

/* ----------------------------------------------------------------------------
 * Partie_creer : à appeler UNE fois au démarrage du jeu.
 * Appelée par : Jeu_creer (jeu.c, Mohamed) et les tests.
 * ------------------------------------------------------------------------- */
void Partie_creer(Partie *partie)
{
    /* Lit plugins/ennemis.txt (fonction d'Imad) : remplit partie->types et
     * renvoie combien de types d'ennemis ont été lus. */
    partie->nbTypes = Plugins_chargerEnnemis(CHEMIN_ENNEMIS, partie->types, MAX_TYPES_ENNEMIS);

    /* Deux listes VIDES (liste générique d'Imad). sizeof(Ennemi) = la taille
     * d'un Ennemi en octets : c'est ce qui permet à la même liste de ranger
     * n'importe quel type. &partie->ennemis = l'ADRESSE de la liste, pour que
     * Liste_creer puisse la modifier. */
    Liste_creer(&partie->ennemis, sizeof(Ennemi));
    Liste_creer(&partie->pieces, sizeof(Piece));

    Partie_remettreAZero(partie);   /* vies, score, pièces : valeurs de départ */
}

/* ----------------------------------------------------------------------------
 * Partie_free : rend la mémoire réservée par les deux listes (free).
 * Chaque malloc/realloc doit avoir son free, sinon c'est une fuite mémoire.
 * Appelée par : Jeu_free (jeu.c) et les tests.
 * ------------------------------------------------------------------------- */
void Partie_free(Partie *partie)
{
    Liste_free(&partie->ennemis);
    Liste_free(&partie->pieces);
}

/* ----------------------------------------------------------------------------
 * Partie_remettreAZero : nouvelle partie => vies au maximum, score et pièces à 0.
 * Ne touche PAS au niveau : quand on passe au niveau suivant, on garde ses vies.
 * Appelée par : Partie_creer, Jeu_nouvellePartie (jeu.c).
 * ------------------------------------------------------------------------- */
void Partie_remettreAZero(Partie *partie)
{
    partie->vies = VIES_DEPART;     /* 3 vies (config.h) */
    partie->score = 0;
    partie->piecesRamassees = 0;
}


/* ============================================================================
 * 3. CHARGER UN NIVEAU
 * ========================================================================== */

/* ----------------------------------------------------------------------------
 * ajouterPiece (PRIVÉE) : crée une Piece dans la tuile (colonne, ligne) et
 * l'ajoute à la liste des pièces.
 * Appelée par : Partie_chargerNiveau, sur chaque 'C' de la carte.
 * ------------------------------------------------------------------------- */
static void ajouterPiece(Partie *partie, int colonne, int ligne)
{
    Piece piece;   /* une pièce locale...                                          */
    piece.corps = Entite_creer(colonne, ligne, TAILLE_PIECE, TAILLE_PIECE); /* carré 16x16 */
    piece.prise = 0;                          /* pas encore ramassée               */
    Liste_ajouter(&partie->pieces, &piece);   /* ...COPIÉE dans la liste (memcpy) :
                                                 la variable locale peut disparaître
                                                 à la fin de la fonction sans souci */
}

/* ----------------------------------------------------------------------------
 * ajouterEnnemi (PRIVÉE) : crée un Ennemi du type demandé dans la tuile
 * (colonne, ligne) et l'ajoute à la liste des ennemis.
 * type = indice dans partie->types (0 = 1re ligne de plugins/ennemis.txt).
 * Appelée par : Partie_chargerNiveau, sur chaque chiffre '1'..'9' de la carte.
 * ------------------------------------------------------------------------- */
static void ajouterEnnemi(Partie *partie, int type, int colonne, int ligne)
{
    /* Sécurité : si la carte utilise un chiffre dont le type n'existe pas dans
     * le fichier plugin (ex. '7' alors qu'on a lu 4 types), on n'ajoute rien.
     * Sinon on lirait partie->types[7], une case jamais remplie. */
    if (type >= partie->nbTypes) {
        return;
    }

    Ennemi ennemi;
    /* Sa taille vient de son TYPE (lu dans le plugin) : un Ogre est plus gros
     * qu'une Limace. */
    ennemi.corps = Entite_creer(colonne, ligne, partie->types[type].largeur, partie->types[type].hauteur);
    ennemi.type = type;                        /* pour retrouver vitesse, points, couleur */
    ennemi.pv = partie->types[type].pv;        /* points de vie de départ (boss : plusieurs) */
    ennemi.direction = VERS_LA_GAUCHE;         /* il part vers la gauche                    */
    ennemi.vivant = 1;
    Liste_ajouter(&partie->ennemis, &ennemi);  /* copié dans la liste                       */
}

/* ----------------------------------------------------------------------------
 * Partie_chargerNiveau : lit un fichier de niveau et le transforme en partie
 * jouable. Dans le fichier, certaines lettres ne sont pas du décor mais des
 * OBJETS qui vont bouger ou disparaître :
 *     'P'       -> position de départ du joueur
 *     'C'       -> une pièce (dans la liste des pièces)
 *     '1'..'9'  -> un ennemi (dans la liste des ennemis)
 * Une fois transformées, ces cases sont remplacées par du vide : les objets
 * vivent dans les LISTES, plus dans la grille.
 * Renvoie 1 si OK, 0 si le fichier n'existe pas.
 * Appelée par : lancerNiveau (jeu.c) — au début d'un niveau ET pour le
 *               recommencer après une vie perdue — et les tests.
 * ------------------------------------------------------------------------- */
unsigned int Partie_chargerNiveau(Partie *partie, const char *chemin)
{
    /* Lecture du fichier dans la grille (fonction d'Imad). En cas d'échec, on
     * s'arrête tout de suite et on prévient l'appelant avec 0. */
    if (!Niveau_charger(&partie->niveau, chemin)) {
        return 0;
    }

    /* On vide les listes (sans rendre la mémoire) : on ne garde pas les ennemis
     * et pièces du niveau précédent. */
    Liste_vider(&partie->ennemis);
    Liste_vider(&partie->pieces);
    /* Position par défaut du joueur (tuile 0, 0) au cas où la carte n'a pas de 'P'. */
    partie->joueur = Entite_creer(0, 0, LARGEUR_JOUEUR, HAUTEUR_JOUEUR);

    /* On parcourt TOUTE la grille, ligne par ligne, colonne par colonne. */
    for (int ligne = 0; ligne < NIVEAU_HAUTEUR; ligne++) {
        for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
            char tuile = Niveau_tuile(&partie->niveau, colonne, ligne);
            /* Les chiffres se suivent dans la table ASCII : '1' <= tuile <= '9'
             * veut dire « c'est un chiffre de 1 à 9 ». Le résultat (0 ou 1) est
             * rangé dans un unsigned int. */
            unsigned int estUnEnnemi = tuile >= TUILE_ENNEMI_1 && tuile <= TUILE_ENNEMI_9;

            if (tuile == TUILE_DEPART) {           /* 'P' : on place le joueur ici */
                partie->joueur = Entite_creer(colonne, ligne, LARGEUR_JOUEUR, HAUTEUR_JOUEUR);
            }
            if (tuile == TUILE_PIECE) {            /* 'C' : une pièce                */
                ajouterPiece(partie, colonne, ligne);
            }
            if (estUnEnnemi) {
                /* tuile - '1' donne le numéro du type : '1' -> 0, '2' -> 1...
                 * (calcul sur les codes ASCII). */
                ajouterEnnemi(partie, tuile - TUILE_ENNEMI_1, colonne, ligne);
            }
            /* Ces trois sortes de cases deviennent du vide dans la grille. */
            if (tuile == TUILE_DEPART || tuile == TUILE_PIECE || estUnEnnemi) {
                Niveau_poser(&partie->niveau, colonne, ligne, TUILE_VIDE);
            }
        }
    }
    return 1;   /* tout s'est bien passé */
}


/* ============================================================================
 * 4. UNE IMAGE DE JEU
 * Partie_avancer (tout en bas) appelle les 6 fonctions qui suivent, dans l'ordre.
 * ========================================================================== */

/* ----------------------------------------------------------------------------
 * deplacerJoueur (PRIVÉE) : traduit les Commandes en vitesses, puis fait bouger
 * le joueur avec la physique.
 * Appelée par : Partie_avancer (étape 1).
 * ------------------------------------------------------------------------- */
static void deplacerJoueur(Partie *partie, Commandes commandes)
{
    /* Raccourci : un pointeur vers le joueur, pour écrire joueur->x au lieu de
     * partie->joueur.x partout. Comme c'est un POINTEUR (et pas une copie),
     * les modifications touchent bien le vrai joueur. */
    Entite *joueur = &partie->joueur;

    /* Vitesse : marche (3) ou course (5) si Shift est appuyé. */
    int vitesse = VITESSE_MARCHE;
    if (commandes.courir) {
        vitesse = VITESSE_COURSE;
    }

    /* Mouvement horizontal : pas de touche = on s'arrête net (pas d'élan). */
    joueur->vitesseX = 0;
    if (commandes.gauche) {
        joueur->vitesseX = -vitesse;   /* négatif = vers la gauche */
    }
    if (commandes.droite) {
        joueur->vitesseX = vitesse;    /* positif = vers la droite (gagne si les deux sont appuyées) */
    }

    /* Saut : SEULEMENT si on est au sol (auSol a été rempli par Entite_deplacer
     * à l'image précédente). Sinon, en maintenant Espace, on volerait. */
    if (commandes.saut && joueur->auSol) {
        joueur->vitesseY = -VITESSE_SAUT;   /* négatif = vers le HAUT */
    }

    /* La physique fait le reste : gravité, murs, sol, plafond. */
    Entite_deplacer(joueur, &partie->niveau);
}

/* ----------------------------------------------------------------------------
 * deplacerEnnemis (PRIVÉE) : chaque ennemi vivant avance dans sa direction,
 * fait demi-tour contre un mur, et meurt s'il tombe dans un trou.
 * Appelée par : Partie_avancer (étape 2).
 * ------------------------------------------------------------------------- */
static void deplacerEnnemis(Partie *partie)
{
    for (int i = 0; i < partie->ennemis.taille; i++) {
        /* Liste_element renvoie l'ADRESSE de l'ennemi numéro i (un void *,
         * converti automatiquement en Ennemi *) : on modifie le vrai ennemi. */
        Ennemi *ennemi = Liste_element(&partie->ennemis, i);
        if (ennemi->vivant) {   /* les ennemis morts restent dans la liste mais ne bougent plus */
            /* direction (-1 ou +1) x vitesse de son type = vitesse signée. */
            ennemi->corps.vitesseX = ennemi->direction * partie->types[ennemi->type].vitesse;
            /* MÊME physique que le joueur : gravité, murs, sol. */
            Entite_deplacer(&ennemi->corps, &partie->niveau);

            if (ennemi->corps.toucheMur) {
                ennemi->direction = -ennemi->direction;   /* demi-tour : -1 <-> +1 */
            }
            if (ennemi->corps.y > HAUTEUR_ECRAN) {
                ennemi->vivant = 0;                       /* tombé sous l'écran : mort */
            }
        }
    }
}

/* ----------------------------------------------------------------------------
 * ramasserPieces (PRIVÉE) : chaque pièce pas encore prise que le joueur touche
 * est ramassée (+1 pièce, +100 points).
 * Appelée par : Partie_avancer (étape 3).
 * ------------------------------------------------------------------------- */
static void ramasserPieces(Partie *partie)
{
    for (int i = 0; i < partie->pieces.taille; i++) {
        Piece *piece = Liste_element(&partie->pieces, i);
        /* !piece->prise : « pas encore prise » (! = NON). Sans ce test, une
         * même pièce rapporterait des points à chaque image. */
        if (!piece->prise && Entite_touche(&partie->joueur, &piece->corps)) {
            piece->prise = 1;                 /* elle ne sera plus dessinée ni comptée */
            partie->piecesRamassees++;        /* ++ : ajoute 1                          */
            partie->score += POINTS_PIECE;    /* += : ajoute 100                        */
        }
    }
}

/* ----------------------------------------------------------------------------
 * ecraserEnnemis (PRIVÉE) : le joueur saute-t-il SUR un ennemi ?
 * C'est le cas si, en même temps :
 *   - il descend (vitesseY > 0) ;
 *   - ses pieds sont dans les MARGE_ECRASEMENT (20) premiers pixels du haut de
 *     l'ennemi (donc il arrive par le dessus, pas par le côté) ;
 *   - les deux rectangles se touchent.
 * Alors l'ennemi perd 1 pv (mort à 0, et le joueur gagne ses points) et le
 * joueur rebondit.
 * Appelée par : Partie_avancer (étape 4), AVANT joueurToucheUnEnnemi.
 * ------------------------------------------------------------------------- */
static void ecraserEnnemis(Partie *partie)
{
    Entite *joueur = &partie->joueur;

    for (int i = 0; i < partie->ennemis.taille; i++) {
        Ennemi *ennemi = Liste_element(&partie->ennemis, i);
        int piedsDuJoueur = joueur->y + joueur->hauteur;   /* y du bas du joueur */
        /* piedsDuJoueur - haut de l'ennemi = de combien les pieds sont
         * « enfoncés » dans l'ennemi. Moins de 20 px = on est sur le dessus. */
        unsigned int tombeDessus = joueur->vitesseY > 0
                        && piedsDuJoueur - ennemi->corps.y < MARGE_ECRASEMENT;

        if (ennemi->vivant && tombeDessus && Entite_touche(joueur, &ennemi->corps)) {
            ennemi->pv--;                       /* un coup de plus                        */
            if (ennemi->pv <= 0) {              /* plus de pv : il meurt                  */
                ennemi->vivant = 0;
                partie->score += partie->types[ennemi->type].points;   /* points de son type */
            }
            /* On replace le joueur PILE au-dessus de l'ennemi. Comme les < de
             * Entite_touche sont stricts, ils ne se touchent plus : à l'étape 5,
             * joueurToucheUnEnnemi ne comptera pas une vie perdue (important
             * pour un boss qui a encore des pv). */
            joueur->y = ennemi->corps.y - joueur->hauteur;
            joueur->vitesseY = -VITESSE_REBOND;   /* petit rebond vers le haut */
        }
    }
}

/* ----------------------------------------------------------------------------
 * joueurToucheUnEnnemi (PRIVÉE) : 1 si le joueur touche encore un ennemi vivant
 * (après l'écrasement, ça ne peut être qu'un contact par le côté ou par dessous).
 * Appelée par : Partie_avancer (étape 5).
 * ------------------------------------------------------------------------- */
static unsigned int joueurToucheUnEnnemi(Partie *partie)
{
    for (int i = 0; i < partie->ennemis.taille; i++) {
        Ennemi *ennemi = Liste_element(&partie->ennemis, i);
        if (ennemi->vivant && Entite_touche(&partie->joueur, &ennemi->corps)) {
            return 1;   /* un seul contact suffit */
        }
    }
    return 0;
}

/* ----------------------------------------------------------------------------
 * joueurAuDrapeau (PRIVÉE) : 1 si la colonne où se trouve le CENTRE du joueur
 * contient un drapeau 'F', à n'importe quelle hauteur.
 * (À savoir dire à l'oral : on ne regarde que la colonne, pas la hauteur.)
 * Appelée par : Partie_avancer (étape 6).
 * ------------------------------------------------------------------------- */
static unsigned int joueurAuDrapeau(Partie *partie)
{
    /* x du centre du joueur, converti en numéro de colonne. */
    int colonne = Niveau_numeroTuile(partie->joueur.x + partie->joueur.largeur / 2);
    for (int ligne = 0; ligne < NIVEAU_HAUTEUR; ligne++) {   /* toute la colonne, de haut en bas */
        if (Niveau_tuile(&partie->niveau, colonne, ligne) == TUILE_DRAPEAU) {
            return 1;
        }
    }
    return 0;
}

/* ----------------------------------------------------------------------------
 * Partie_avancer : fait avancer le jeu d'UNE image (appelée 60 fois par seconde).
 * L'ORDRE COMPTE :
 *   1. le joueur bouge        4. il écrase les ennemis sous ses pieds
 *   2. les ennemis bougent    5. vie perdue s'il touche encore un ennemi ou tombe
 *   3. il ramasse les pièces  6. victoire s'il est dans la colonne du drapeau
 * Renvoie ce qui s'est passé (EtatPartie) : c'est jeu.c (Mohamed) qui décide
 * quoi faire (relancer le niveau, écran de victoire, Game Over).
 * Appelée par : mettreAJourPartie (jeu.c) et les tests.
 * ------------------------------------------------------------------------- */
EtatPartie Partie_avancer(Partie *partie, Commandes commandes)
{
    deplacerJoueur(partie, commandes);   /* 1 */
    deplacerEnnemis(partie);             /* 2 */
    ramasserPieces(partie);              /* 3 */
    ecraserEnnemis(partie);              /* 4 : AVANT le test de contact (étape 5) */

    /* 5. Tombé sous le bas de l'écran = tombé dans un trou. */
    unsigned int tombeDansUnTrou = partie->joueur.y > HAUTEUR_ECRAN;
    if (joueurToucheUnEnnemi(partie) || tombeDansUnTrou) {   /* || = OU */
        partie->vies--;
        if (partie->vies <= 0) {
            return PARTIE_PERDUE;        /* plus de vies : Game Over        */
        }
        return PARTIE_VIE_PERDUE;        /* jeu.c va recharger le niveau    */
    }

    /* 6. Le drapeau. */
    if (joueurAuDrapeau(partie)) {
        return PARTIE_GAGNEE;
    }
    return PARTIE_EN_COURS;              /* rien de spécial : on continue   */
}
