#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "bg.h"

void initialiserFond(BG *bg, SDL_Renderer *renderer)
{
    SDL_Surface *surface_chargee;

    bg->camera_x = 0;
    bg->camera_y = 0;
    bg->niveau   = 1;

    surface_chargee  = IMG_Load("level1.png");
    bg->image_fond1  = SDL_CreateTextureFromSurface(renderer, surface_chargee);
    SDL_FreeSurface(surface_chargee);

    surface_chargee  = IMG_Load("level2.png");
    bg->image_fond2  = SDL_CreateTextureFromSurface(renderer, surface_chargee);
    SDL_FreeSurface(surface_chargee);
}

void afficherFond(BG *bg, SDL_Renderer *renderer)
{
    SDL_Texture *image_fond;
    int largeur_image;
    int hauteur_image;
    int dessine_x;
    int dessine_y;
    int offset_x;
    int offset_y;
    int disponible_x;
    int disponible_y;
    int a_dessiner_x;
    int a_dessiner_y;
    SDL_Rect source;
    SDL_Rect destination;

    if (bg->niveau == 1)
    {
        image_fond = bg->image_fond1;
    }
    else
    {
        image_fond = bg->image_fond2;
    }

    if (image_fond == NULL)
    {
        return;
    }

    largeur_image = 0;
    hauteur_image = 0;
    SDL_QueryTexture(image_fond, NULL, NULL, &largeur_image, &hauteur_image);

    dessine_y = 0;
    while (dessine_y < 968)
    {
        offset_y      = (bg->camera_y + dessine_y) % hauteur_image;
        disponible_y  = hauteur_image - offset_y;
        a_dessiner_y  = 968 - dessine_y;

        if (a_dessiner_y > disponible_y)
        {
            a_dessiner_y = disponible_y;
        }

        dessine_x = 0;
        while (dessine_x < 1280)
        {
            offset_x     = (bg->camera_x + dessine_x) % largeur_image;
            disponible_x = largeur_image - offset_x;
            a_dessiner_x = 1280 - dessine_x;

            if (a_dessiner_x > disponible_x)
            {
                a_dessiner_x = disponible_x;
            }

            source.x = offset_x;
            source.y = offset_y;
            source.w = a_dessiner_x;
            source.h = a_dessiner_y;

            destination.x = dessine_x;
            destination.y = dessine_y;
            destination.w = a_dessiner_x;
            destination.h = a_dessiner_y;

            SDL_RenderCopy(renderer, image_fond, &source, &destination);

            dessine_x = dessine_x + a_dessiner_x;
        }

        dessine_y = dessine_y + a_dessiner_y;
    }
}

void defilement(BG *bg, int direction, int pas)
{
    int maximum_monde;

    if (bg->niveau == 1)
    {
        maximum_monde = 5500;
    }
    else
    {
        maximum_monde = 6000;
    }

    if (direction == 1)
    {
        bg->camera_x = bg->camera_x + pas;

        if (bg->camera_x > maximum_monde - 1280)
        {
            bg->camera_x = maximum_monde - 1280;
        }
    }
    else
    {
        bg->camera_x = bg->camera_x - pas;

        if (bg->camera_x < 0)
        {
            bg->camera_x = 0;
        }
    }
}

int menu_niveau_fini(SDL_Renderer *renderer, TTF_Font *police, SDL_Event *evenement)
{
    SDL_Surface *surface_texte;
    SDL_Texture *image_texte;
    SDL_Rect     rectangle_fond;
    SDL_Rect     rectangle_bouton;
    SDL_Rect     position_affichage;
    SDL_Color    couleur_blanc;
    int          souris_x;
    int          souris_y;

    couleur_blanc.r = 255;
    couleur_blanc.g = 255;
    couleur_blanc.b = 255;
    couleur_blanc.a = 255;

    /* fond semi-transparent */
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 160);
    rectangle_fond.x = 0;
    rectangle_fond.y = 0;
    rectangle_fond.w = 1280;
    rectangle_fond.h = 968;
    SDL_RenderFillRect(renderer, &rectangle_fond);

    /* titre */
    if (police != NULL)
    {
        surface_texte = TTF_RenderText_Blended(police, "NIVEAU TERMINE", couleur_blanc);

        if (surface_texte != NULL)
        {
            image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
            position_affichage.x = 1280 / 2 - surface_texte->w / 2;
            position_affichage.y = 968 / 2 - 120;
            position_affichage.w = surface_texte->w;
            position_affichage.h = surface_texte->h;
            SDL_RenderCopy(renderer, image_texte, NULL, &position_affichage);
            SDL_DestroyTexture(image_texte);
            SDL_FreeSurface(surface_texte);
        }
    }

    /* bouton */
    rectangle_bouton.x = 1280 / 2 - 200;
    rectangle_bouton.y = 968 / 2 + 10;
    rectangle_bouton.w = 400;
    rectangle_bouton.h = 70;
    SDL_SetRenderDrawColor(renderer, 60, 180, 60, 230);
    SDL_RenderFillRect(renderer, &rectangle_bouton);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &rectangle_bouton);

    if (police != NULL)
    {
        surface_texte = TTF_RenderText_Blended(police, "NIVEAU SUIVANT  [ENTREE]", couleur_blanc);

        if (surface_texte != NULL)
        {
            image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
            position_affichage.x = rectangle_bouton.x + 30;
            position_affichage.y = rectangle_bouton.y + 18;
            position_affichage.w = surface_texte->w;
            position_affichage.h = surface_texte->h;
            SDL_RenderCopy(renderer, image_texte, NULL, &position_affichage);
            SDL_DestroyTexture(image_texte);
            SDL_FreeSurface(surface_texte);
        }
    }

    /* detection clavier */
    if (evenement->type == SDL_KEYDOWN)
    {
        if (evenement->key.keysym.sym == SDLK_RETURN || evenement->key.keysym.sym == SDLK_SPACE)
        {
            return 1;
        }
    }

    /* detection souris */
    if (evenement->type == SDL_MOUSEBUTTONDOWN)
    {
        souris_x = evenement->button.x;
        souris_y = evenement->button.y;

        if (souris_x >= rectangle_bouton.x && souris_x <= rectangle_bouton.x + rectangle_bouton.w
         && souris_y >= rectangle_bouton.y && souris_y <= rectangle_bouton.y + rectangle_bouton.h)
        {
            return 1;
        }
    }

    return 0;
}
