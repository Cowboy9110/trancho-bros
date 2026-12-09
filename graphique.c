#include "graphique.h"
#include <SDL.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define AUCUNE_TOUCHE   (-1)
#define NB_LETTRES      41
#define LARGEUR_LETTRE  5
#define HAUTEUR_LETTRE  7
#define PAS_DES_LETTRES 6
#define MILLISECONDES_PAR_IMAGE (1000 / IMAGES_PAR_SECONDE)

typedef struct {
    char        caractere;
    const char *lignes[HAUTEUR_LETTRE];
} Lettre;

static const Lettre POLICE[NB_LETTRES] = {
    { ' ', { ".....", ".....", ".....", ".....", ".....", ".....", "....." } },
    { 'A', { ".###.", "#...#", "#...#", "#####", "#...#", "#...#", "#...#" } },
    { 'B', { "####.", "#...#", "#...#", "####.", "#...#", "#...#", "####." } },
    { 'C', { ".###.", "#...#", "#....", "#....", "#....", "#...#", ".###." } },
    { 'D', { "####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####." } },
    { 'E', { "#####", "#....", "#....", "####.", "#....", "#....", "#####" } },
    { 'F', { "#####", "#....", "#....", "####.", "#....", "#....", "#...." } },
    { 'G', { ".###.", "#...#", "#....", "#.###", "#...#", "#...#", ".####" } },
    { 'H', { "#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#" } },
    { 'I', { ".###.", "..#..", "..#..", "..#..", "..#..", "..#..", ".###." } },
    { 'J', { "..###", "...#.", "...#.", "...#.", "...#.", "#..#.", ".##.." } },
    { 'K', { "#...#", "#..#.", "#.#..", "##...", "#.#..", "#..#.", "#...#" } },
    { 'L', { "#....", "#....", "#....", "#....", "#....", "#....", "#####" } },
    { 'M', { "#...#", "##.##", "#.#.#", "#.#.#", "#...#", "#...#", "#...#" } },
    { 'N', { "#...#", "##..#", "#.#.#", "#..##", "#...#", "#...#", "#...#" } },
    { 'O', { ".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###." } },
    { 'P', { "####.", "#...#", "#...#", "####.", "#....", "#....", "#...." } },
    { 'Q', { ".###.", "#...#", "#...#", "#...#", "#.#.#", "#..#.", ".##.#" } },
    { 'R', { "####.", "#...#", "#...#", "####.", "#.#..", "#..#.", "#...#" } },
    { 'S', { ".####", "#....", "#....", ".###.", "....#", "....#", "####." } },
    { 'T', { "#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.." } },
    { 'U', { "#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###." } },
    { 'V', { "#...#", "#...#", "#...#", "#...#", "#...#", ".#.#.", "..#.." } },
    { 'W', { "#...#", "#...#", "#...#", "#.#.#", "#.#.#", "##.##", "#...#" } },
    { 'X', { "#...#", "#...#", ".#.#.", "..#..", ".#.#.", "#...#", "#...#" } },
    { 'Y', { "#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#.." } },
    { 'Z', { "#####", "....#", "...#.", "..#..", ".#...", "#....", "#####" } },
    { '0', { ".###.", "#...#", "#..##", "#.#.#", "##..#", "#...#", ".###." } },
    { '1', { "..#..", ".##..", "..#..", "..#..", "..#..", "..#..", ".###." } },
    { '2', { ".###.", "#...#", "....#", "...#.", "..#..", ".#...", "#####" } },
    { '3', { "#####", "...#.", "..#..", "...#.", "....#", "#...#", ".###." } },
    { '4', { "...#.", "..##.", ".#.#.", "#..#.", "#####", "...#.", "...#." } },
    { '5', { "#####", "#....", "####.", "....#", "....#", "#...#", ".###." } },
    { '6', { "..##.", ".#...", "#....", "####.", "#...#", "#...#", ".###." } },
    { '7', { "#####", "....#", "...#.", "..#..", ".#...", ".#...", ".#..." } },
    { '8', { ".###.", "#...#", "#...#", ".###.", "#...#", "#...#", ".###." } },
    { '9', { ".###.", "#...#", "#...#", ".####", "....#", "...#.", ".##.." } },
    { ':', { ".....", ".##..", ".##..", ".....", ".##..", ".##..", "....." } },
    { '-', { ".....", ".....", ".....", "#####", ".....", ".....", "....." } },
    { '!', { "..#..", "..#..", "..#..", "..#..", "..#..", ".....", "..#.." } },
    { '#', { ".#.#.", ".#.#.", "#####", ".#.#.", "#####", ".#.#.", ".#.#." } },
};

static SDL_Window   *fenetre = NULL;
static SDL_Renderer *rendu = NULL;

static bool toucheEnfoncee[NB_TOUCHES];
static bool toucheEnfonceeAvant[NB_TOUCHES];
static bool fenetreFermee = false;
static int  sourisX = 0;
static int  sourisY = 0;
static bool clicGauche = false;
static bool clicDroit = false;
static int  heureDebutImage = 0;

bool Graphique_ouvrir(const char *titre)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init : %s\n", SDL_GetError());
        return false;
    }
    fenetre = SDL_CreateWindow(titre, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               LARGEUR_ECRAN, HAUTEUR_ECRAN, SDL_WINDOW_SHOWN);
    rendu = SDL_CreateRenderer(fenetre, -1, SDL_RENDERER_SOFTWARE);
    if (fenetre == NULL || rendu == NULL) {
        fprintf(stderr, "Ouverture de la fenetre : %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }
    return true;
}

void Graphique_fermer(void)
{
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
}

void Graphique_effacer(Couleur couleur)
{
    SDL_SetRenderDrawColor(rendu, couleur.rouge, couleur.vert, couleur.bleu, 255);
    SDL_RenderClear(rendu);
}

void Graphique_afficher(void)
{
    SDL_RenderPresent(rendu);

    int tempsPasse = SDL_GetTicks() - heureDebutImage;
    if (tempsPasse < MILLISECONDES_PAR_IMAGE) {
        SDL_Delay(MILLISECONDES_PAR_IMAGE - tempsPasse);
    }
    heureDebutImage = SDL_GetTicks();
}

void Graphique_rectangle(int x, int y, int largeur, int hauteur, Couleur couleur)
{
    SDL_Rect rectangle = { x, y, largeur, hauteur };
    SDL_SetRenderDrawColor(rendu, couleur.rouge, couleur.vert, couleur.bleu, 255);
    SDL_RenderFillRect(rendu, &rectangle);
}

static const Lettre *chercherLettre(char caractere)
{
    char majuscule = toupper(caractere);
    for (int i = 0; i < NB_LETTRES; i++) {
        if (POLICE[i].caractere == majuscule) {
            return &POLICE[i];
        }
    }
    return &POLICE[0];
}

void Graphique_texte(const char *texte, int x, int y, int zoom, Couleur couleur)
{
    for (int i = 0; texte[i] != '\0'; i++) {
        const Lettre *lettre = chercherLettre(texte[i]);
        int xLettre = x + i * PAS_DES_LETTRES * zoom;

        for (int ligne = 0; ligne < HAUTEUR_LETTRE; ligne++) {
            for (int colonne = 0; colonne < LARGEUR_LETTRE; colonne++) {
                if (lettre->lignes[ligne][colonne] == '#') {
                    Graphique_rectangle(xLettre + colonne * zoom, y + ligne * zoom, zoom, zoom, couleur);
                }
            }
        }
    }
}

void Graphique_texteCentre(const char *texte, int y, int zoom, Couleur couleur)
{
    int largeurTexte = strlen(texte) * PAS_DES_LETTRES * zoom;
    Graphique_texte(texte, (LARGEUR_ECRAN - largeurTexte) / 2, y, zoom, couleur);
}

static int toucheDuJeu(SDL_Keycode code)
{
    switch (code) {
    case SDLK_LEFT:
        return TOUCHE_GAUCHE;
    case SDLK_RIGHT:
        return TOUCHE_DROITE;
    case SDLK_SPACE:
    case SDLK_UP:
        return TOUCHE_SAUT;
    case SDLK_LSHIFT:
    case SDLK_RSHIFT:
        return TOUCHE_COURSE;
    case SDLK_RETURN:
        return TOUCHE_ENTREE;
    case SDLK_ESCAPE:
        return TOUCHE_ECHAP;
    case SDLK_TAB:
        return TOUCHE_TAB;
    case SDLK_e:
        return TOUCHE_E;
    default:
        return AUCUNE_TOUCHE;
    }
}

void Entrees_lire(void)
{
    for (int touche = 0; touche < NB_TOUCHES; touche++) {
        toucheEnfonceeAvant[touche] = toucheEnfoncee[touche];
    }

    SDL_Event evenement;
    while (SDL_PollEvent(&evenement)) {
        if (evenement.type == SDL_QUIT) {
            fenetreFermee = true;
        }
        if (evenement.type == SDL_KEYDOWN || evenement.type == SDL_KEYUP) {
            int touche = toucheDuJeu(evenement.key.keysym.sym);
            if (touche != AUCUNE_TOUCHE) {
                toucheEnfoncee[touche] = (evenement.type == SDL_KEYDOWN);
            }
        }
        if (evenement.type == SDL_MOUSEBUTTONDOWN || evenement.type == SDL_MOUSEBUTTONUP) {
            bool enfonce = (evenement.type == SDL_MOUSEBUTTONDOWN);
            if (evenement.button.button == SDL_BUTTON_LEFT) {
                clicGauche = enfonce;
            }
            if (evenement.button.button == SDL_BUTTON_RIGHT) {
                clicDroit = enfonce;
            }
        }
    }

    SDL_GetMouseState(&sourisX, &sourisY);
}

bool Entrees_fenetreFermee(void)
{
    return fenetreFermee;
}

bool Entrees_toucheEnfoncee(Touche touche)
{
    return toucheEnfoncee[touche];
}

bool Entrees_toucheAppuyee(Touche touche)
{
    return toucheEnfoncee[touche] && !toucheEnfonceeAvant[touche];
}

int Entrees_sourisX(void)
{
    return sourisX;
}

int Entrees_sourisY(void)
{
    return sourisY;
}

bool Entrees_clicGauche(void)
{
    return clicGauche;
}

bool Entrees_clicDroit(void)
{
    return clicDroit;
}
