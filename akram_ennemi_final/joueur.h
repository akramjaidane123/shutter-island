#ifndef JOUEUR_H
#define JOUEUR_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

typedef struct {
    SDL_Texture *image;
    SDL_Rect     position;
    SDL_Rect     images_decoupees[6][11];
    int          direction;
    int          derniere_direction;
    int          numero_image;
    int          en_attaque;
    int          score_vie;
    int          minuterie_touche;
    int          vie_affichee;
    int          vie_cible;
    double       vitesse;
    double       acceleration;
    double       vitesse_saut;
    double       deplacement;
    int          sol;
    int          en_saut;
} perso;

void initialiserPerso  (perso *p, SDL_Renderer *renderer);
void afficherPerso     (perso *p, SDL_Renderer *renderer);
void animerPerso       (perso *p);
void deplacerJoueur    (perso *p, int duree);
void saut              (perso *p);
void attaquer          (perso *p);

#endif
