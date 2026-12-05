#include "partie.h"

#define PRESQUE_RIEN       0.01f
#define VERS_LA_GAUCHE     (-1)
#define CAPACITE_DE_DEPART 16

Entite Entite_creer(int colonne, int ligne, int largeur, int hauteur)
{
    Entite entite;
    entite.x = colonne * TAILLE_TUILE + (TAILLE_TUILE - largeur) / 2;
    entite.y = (ligne + 1) * TAILLE_TUILE - hauteur;
    entite.vitesseX = 0;
    entite.vitesseY = 0;
    entite.largeur = largeur;
    entite.hauteur = hauteur;
    entite.auSol = false;
    entite.toucheMur = false;
    return entite;
}

bool Entite_touche(Entite *premiere, Entite *seconde)
{
    return premiere->x < seconde->x + seconde->largeur
        && seconde->x < premiere->x + premiere->largeur
        && premiere->y < seconde->y + seconde->hauteur
        && seconde->y < premiere->y + premiere->hauteur;
}

static bool estDansLeDecor(Entite *entite, Niveau *niveau)
{
    int colonneGauche = Niveau_numeroTuile(entite->x);
    int colonneDroite = Niveau_numeroTuile(entite->x + entite->largeur - PRESQUE_RIEN);
    int ligneHaut = Niveau_numeroTuile(entite->y);
    int ligneBas = Niveau_numeroTuile(entite->y + entite->hauteur - PRESQUE_RIEN);

    for (int ligne = ligneHaut; ligne <= ligneBas; ligne++) {
        for (int colonne = colonneGauche; colonne <= colonneDroite; colonne++) {
            if (Niveau_estSolide(niveau, colonne, ligne)) {
                return true;
            }
        }
    }
    return false;
}

void Entite_deplacer(Entite *entite, Niveau *niveau)
{
    entite->vitesseY += GRAVITE * DUREE_IMAGE;
    if (entite->vitesseY > VITESSE_CHUTE_MAX) {
        entite->vitesseY = VITESSE_CHUTE_MAX;
    }

    entite->toucheMur = false;
    entite->x += entite->vitesseX * DUREE_IMAGE;
    if (estDansLeDecor(entite, niveau)) {
        if (entite->vitesseX > 0) {
            int colonneDuMur = Niveau_numeroTuile(entite->x + entite->largeur - PRESQUE_RIEN);
            entite->x = colonneDuMur * TAILLE_TUILE - entite->largeur;
        } else {
            int colonneDuMur = Niveau_numeroTuile(entite->x);
            entite->x = (colonneDuMur + 1) * TAILLE_TUILE;
        }
        entite->vitesseX = 0;
        entite->toucheMur = true;
    }

    entite->auSol = false;
    entite->y += entite->vitesseY * DUREE_IMAGE;
    if (estDansLeDecor(entite, niveau)) {
        if (entite->vitesseY > 0) {
            int ligneDuSol = Niveau_numeroTuile(entite->y + entite->hauteur - PRESQUE_RIEN);
            entite->y = ligneDuSol * TAILLE_TUILE - entite->hauteur;
            entite->auSol = true;
        } else {
            int ligneDuPlafond = Niveau_numeroTuile(entite->y);
            entite->y = (ligneDuPlafond + 1) * TAILLE_TUILE;
        }
        entite->vitesseY = 0;
    }
}

bool Partie_creer(Partie *partie)
{
    partie->nbTypes = Plugins_chargerEnnemis(CHEMIN_ENNEMIS, partie->types, MAX_TYPES_ENNEMIS);
    Niveau_vider(&partie->niveau);
    Partie_remettreAZero(partie);

    return Liste_creer(&partie->ennemis, CAPACITE_DE_DEPART, sizeof(Ennemi), NULL, NULL)
        && Liste_creer(&partie->pieces, CAPACITE_DE_DEPART, sizeof(Piece), NULL, NULL);
}

void Partie_free(Partie *partie)
{
    Liste_free(&partie->ennemis);
    Liste_free(&partie->pieces);
}

void Partie_remettreAZero(Partie *partie)
{
    partie->vies = VIES_DEPART;
    partie->score = 0;
    partie->piecesRamassees = 0;
}

static void placerJoueur(Partie *partie, int colonne, int ligne)
{
    partie->joueurAuDepart = Entite_creer(colonne, ligne, LARGEUR_JOUEUR, HAUTEUR_JOUEUR);
    partie->joueur = partie->joueurAuDepart;
}

static void ajouterPiece(Partie *partie, int colonne, int ligne)
{
    Piece piece;
    piece.corps = Entite_creer(colonne, ligne, TAILLE_PIECE, TAILLE_PIECE);
    piece.prise = false;
    Liste_ajouter(&partie->pieces, &piece);
}

static void ajouterEnnemi(Partie *partie, int type, int colonne, int ligne)
{
    if (type >= partie->nbTypes) {
        return;
    }

    Ennemi ennemi;
    ennemi.corpsAuDepart = Entite_creer(colonne, ligne, partie->types[type].largeur, partie->types[type].hauteur);
    ennemi.corps = ennemi.corpsAuDepart;
    ennemi.type = type;
    ennemi.pv = partie->types[type].pv;
    ennemi.direction = VERS_LA_GAUCHE;
    ennemi.vivant = true;
    Liste_ajouter(&partie->ennemis, &ennemi);
}

bool Partie_chargerNiveau(Partie *partie, const char *chemin)
{
    if (!Niveau_charger(&partie->niveau, chemin)) {
        return false;
    }

    Liste_vider(&partie->ennemis);
    Liste_vider(&partie->pieces);
    placerJoueur(partie, 0, 0);

    for (int ligne = 0; ligne < NIVEAU_HAUTEUR; ligne++) {
        for (int colonne = 0; colonne < NIVEAU_LARGEUR; colonne++) {
            char tuile = Niveau_tuile(&partie->niveau, colonne, ligne);
            bool estUnEnnemi = tuile >= TUILE_ENNEMI_1 && tuile <= TUILE_ENNEMI_9;

            if (tuile == TUILE_DEPART) {
                placerJoueur(partie, colonne, ligne);
            }
            if (tuile == TUILE_PIECE) {
                ajouterPiece(partie, colonne, ligne);
            }
            if (estUnEnnemi) {
                ajouterEnnemi(partie, tuile - TUILE_ENNEMI_1, colonne, ligne);
            }
            if (tuile == TUILE_DEPART || tuile == TUILE_PIECE || estUnEnnemi) {
                Niveau_poser(&partie->niveau, colonne, ligne, TUILE_VIDE);
            }
        }
    }
    return true;
}

static void deplacerJoueur(Partie *partie, Commandes commandes)
{
    Entite *joueur = &partie->joueur;

    float vitesse = VITESSE_MARCHE;
    if (commandes.courir) {
        vitesse = VITESSE_COURSE;
    }

    joueur->vitesseX = 0;
    if (commandes.gauche) {
        joueur->vitesseX = -vitesse;
    }
    if (commandes.droite) {
        joueur->vitesseX = vitesse;
    }
    if (commandes.saut && joueur->auSol) {
        joueur->vitesseY = -VITESSE_SAUT;
    }

    Entite_deplacer(joueur, &partie->niveau);
}

static void deplacerEnnemis(Partie *partie)
{
    for (int i = 0; i < partie->ennemis.taille; i++) {
        Ennemi *ennemi = Liste_element(&partie->ennemis, i);
        if (ennemi->vivant) {
            Entite *corps = &ennemi->corps;
            corps->vitesseX = ennemi->direction * partie->types[ennemi->type].vitesse;
            Entite_deplacer(corps, &partie->niveau);

            if (corps->toucheMur) {
                ennemi->direction = -ennemi->direction;
            }
            if (corps->y > HAUTEUR_ECRAN) {
                ennemi->vivant = false;
            }
        }
    }
}

static void ramasserPieces(Partie *partie)
{
    for (int i = 0; i < partie->pieces.taille; i++) {
        Piece *piece = Liste_element(&partie->pieces, i);
        if (!piece->prise && Entite_touche(&partie->joueur, &piece->corps)) {
            piece->prise = true;
            partie->piecesRamassees++;
            partie->score += POINTS_PIECE;
        }
    }
}

static void ecraser(Partie *partie, Ennemi *ennemi)
{
    ennemi->pv--;
    if (ennemi->pv <= 0) {
        ennemi->vivant = false;
        partie->score += partie->types[ennemi->type].points;
    }
    partie->joueur.y = ennemi->corps.y - partie->joueur.hauteur;
    partie->joueur.vitesseY = -VITESSE_REBOND;
}

static bool joueurBlesseParUnEnnemi(Partie *partie)
{
    Entite *joueur = &partie->joueur;
    bool blesse = false;

    for (int i = 0; i < partie->ennemis.taille; i++) {
        Ennemi *ennemi = Liste_element(&partie->ennemis, i);
        if (ennemi->vivant && Entite_touche(joueur, &ennemi->corps)) {
            float piedsDuJoueur = joueur->y + joueur->hauteur;
            bool tombeSurLaTete = joueur->vitesseY > 0
                               && piedsDuJoueur - ennemi->corps.y < MARGE_ECRASEMENT;
            if (tombeSurLaTete) {
                ecraser(partie, ennemi);
            } else {
                blesse = true;
            }
        }
    }
    return blesse;
}

static bool joueurAuDrapeau(Partie *partie)
{
    int colonne = Niveau_numeroTuile(partie->joueur.x + partie->joueur.largeur / 2);
    for (int ligne = 0; ligne < NIVEAU_HAUTEUR; ligne++) {
        if (Niveau_tuile(&partie->niveau, colonne, ligne) == TUILE_DRAPEAU) {
            return true;
        }
    }
    return false;
}

static void remettreToutLeMondeAuDepart(Partie *partie)
{
    partie->joueur = partie->joueurAuDepart;

    for (int i = 0; i < partie->ennemis.taille; i++) {
        Ennemi *ennemi = Liste_element(&partie->ennemis, i);
        ennemi->corps = ennemi->corpsAuDepart;
        ennemi->pv = partie->types[ennemi->type].pv;
        ennemi->direction = VERS_LA_GAUCHE;
        ennemi->vivant = true;
    }
}

EtatPartie Partie_avancer(Partie *partie, Commandes commandes)
{
    deplacerJoueur(partie, commandes);
    deplacerEnnemis(partie);
    ramasserPieces(partie);

    bool tombeDansUnTrou = partie->joueur.y > HAUTEUR_ECRAN;
    if (joueurBlesseParUnEnnemi(partie) || tombeDansUnTrou) {
        partie->vies--;
        if (partie->vies <= 0) {
            return PARTIE_PERDUE;
        }
        remettreToutLeMondeAuDepart(partie);
    }

    if (joueurAuDrapeau(partie)) {
        return PARTIE_GAGNEE;
    }
    return PARTIE_EN_COURS;
}
