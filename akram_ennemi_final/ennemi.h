#ifndef ENNEMI_H
#define ENNEMI_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

typedef struct {
    SDL_Texture *image;
    SDL_Rect     position;
    SDL_Rect     images_decoupees[8][4];

    int direction;
    int numero_image;
    int etat;           /* 0=patrouille  1=poursuite  2=attaque  3=touche  4=mort */

    int position_min_x;
    int position_max_x;

    int score_vie;
    int minuterie_touche;
    int minuterie_attaque;
    int animation_mort_finie;
    int vie_affichee;
    int vie_cible;

    SDL_Rect     position_objets[6];
    int          position_monde_objets[6];
    int          objet_ramasse[6];

} ennemi;

void initialiserNPC  (ennemi *e, SDL_Renderer *renderer);
void animerNPC       (ennemi *e);
void deplacerNPC     (ennemi *e, SDL_Rect position_joueur);
void afficherNPC     (ennemi *e, SDL_Renderer *renderer);
void frapper_ennemi  (ennemi *e, int degats);
int  collisionBB     (SDL_Rect a, SDL_Rect b);

#endif
