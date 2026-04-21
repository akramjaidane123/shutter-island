#ifndef BG_H
#define BG_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

typedef struct {
    int camera_x;
    int camera_y;
    int niveau;
    SDL_Texture *image_fond1;
    SDL_Texture *image_fond2;
} BG;

void initialiserFond   (BG *bg, SDL_Renderer *renderer);
void afficherFond      (BG *bg, SDL_Renderer *renderer);
void defilement        (BG *bg, int direction, int pas);
int  menu_niveau_fini  (SDL_Renderer *renderer, TTF_Font *police, SDL_Event *evenement);

#endif
