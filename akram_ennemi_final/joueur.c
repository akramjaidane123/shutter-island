#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "joueur.h"

void initialiserPerso(perso *p, SDL_Renderer *renderer)
{
    SDL_Surface *surface_chargee;
    int ligne;
    int colonne;
    int hauteur_courante;

    surface_chargee = IMG_Load("sprite_6rows_transparent.png");
    p->image = SDL_CreateTextureFromSurface(renderer, surface_chargee);
    SDL_FreeSurface(surface_chargee);

    hauteur_courante = 0;
    for (ligne = 0; ligne < 6; ligne = ligne + 1)
    {
        for (colonne = 0; colonne < 11; colonne = colonne + 1)
        {
            p->images_decoupees[ligne][colonne].x = colonne * 150;
            p->images_decoupees[ligne][colonne].y = hauteur_courante;
            p->images_decoupees[ligne][colonne].w = 150;
            p->images_decoupees[ligne][colonne].h = 200;
        }
        hauteur_courante = hauteur_courante + 200;
    }

    p->position.x         = 400;
    p->position.y         = 480;
    p->position.w         = 150;
    p->position.h         = 200;

    p->direction          = 0;
    p->derniere_direction = 1;
    p->numero_image       = 0;
    p->en_attaque         = 0;
    p->score_vie          = 100;
    p->minuterie_touche   = 0;
    p->vie_affichee       = 200;
    p->vie_cible          = 200;
    p->en_saut            = 0;
    p->vitesse_saut       = 0;
    p->sol                = 480;
    p->vitesse            = 0;
    p->acceleration       = 0;
    p->deplacement        = 0;
}

/* affiche le joueur + barre de vie au dessus de lui */
void afficherPerso(perso *p, SDL_Renderer *renderer)
{
    int ligne_sprite;
    int largeur_barre;
    int hauteur_barre;
    int position_barre_x;
    int position_barre_y;
    int portion_remplie;
    SDL_Rect rectangle_fond;
    SDL_Rect rectangle_vie;

    /* clignotement quand touche */
    if (p->minuterie_touche > 0 && (p->minuterie_touche % 4 < 2))
    {
        return;
    }

    if (p->direction == 1)
    {
        p->derniere_direction = 1;
    }

    if (p->direction == -1)
    {
        p->derniere_direction = -1;
    }

    /* choix de la ligne de sprite :
       0=marche droite   1=marche gauche
       2=saut droite     3=saut gauche
       4=attaque droite  5=attaque gauche */

    if (p->en_attaque == 1)
    {
        if (p->derniere_direction == -1)
        {
            ligne_sprite = 5;
        }
        else
        {
            ligne_sprite = 4;
        }
    }
    else if (p->en_saut == 1)
    {
        if (p->derniere_direction == -1)
        {
            ligne_sprite = 3;
        }
        else
        {
            ligne_sprite = 2;
        }
    }
    else if (p->direction == 1)
    {
        ligne_sprite = 0;
    }
    else if (p->direction == -1)
    {
        ligne_sprite = 1;
    }
    else
    {
        p->numero_image = 0;

        if (p->derniere_direction == -1)
        {
            ligne_sprite = 1;
        }
        else
        {
            ligne_sprite = 0;
        }
    }

    SDL_RenderCopy(renderer, p->image, &p->images_decoupees[ligne_sprite][p->numero_image], &p->position);

    /* barre de vie au dessus du joueur */
    largeur_barre    = 80;
    hauteur_barre    = 8;
    position_barre_x = p->position.x + p->position.w / 2 - largeur_barre / 2;
    position_barre_y = p->position.y - 16;

    SDL_SetRenderDrawColor(renderer, 60, 0, 0, 220);
    rectangle_fond.x = position_barre_x;
    rectangle_fond.y = position_barre_y;
    rectangle_fond.w = largeur_barre;
    rectangle_fond.h = hauteur_barre;
    SDL_RenderFillRect(renderer, &rectangle_fond);

    portion_remplie = (p->vie_affichee * largeur_barre) / 200;

    if (portion_remplie > 0)
    {
        SDL_SetRenderDrawColor(renderer, 210, 0, 0, 255);
        rectangle_vie.x = position_barre_x;
        rectangle_vie.y = position_barre_y;
        rectangle_vie.w = portion_remplie;
        rectangle_vie.h = hauteur_barre;
        SDL_RenderFillRect(renderer, &rectangle_vie);
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 180);
    SDL_RenderDrawRect(renderer, &rectangle_fond);
}

void animerPerso(perso *p)
{
    p->numero_image = p->numero_image + 1;

    if (p->numero_image >= 11)
    {
        p->numero_image = 0;

        if (p->en_attaque == 1)
        {
            p->en_attaque = 0;
        }
    }

    if (p->minuterie_touche > 0)
    {
        p->minuterie_touche = p->minuterie_touche - 1;
    }

    if (p->vie_affichee > p->vie_cible)
    {
        p->vie_affichee = p->vie_affichee - 2;
    }

    if (p->vie_affichee < p->vie_cible)
    {
        p->vie_affichee = p->vie_cible;
    }

    SDL_Delay(60);
}

void deplacerJoueur(perso *p, int duree)
{
    p->deplacement = 0.5 * p->acceleration * duree * duree + p->vitesse * duree;

    if (p->direction == 1 && p->position.x < 1560)
    {
        p->position.x = p->position.x + (int)p->deplacement;
    }

    if (p->direction == -1 && p->position.x > 0)
    {
        p->position.x = p->position.x - (int)p->deplacement;
    }
}

void saut(perso *p)
{
    if (p->position.y >= p->sol && p->en_saut == 0)
    {
        p->vitesse_saut = -90;
        p->en_saut      = 1;
    }
}

void attaquer(perso *p)
{
    if (p->en_attaque == 0)
    {
        p->en_attaque   = 1;
        p->numero_image = 0;
    }
}
