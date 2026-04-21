#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "ennemi.h"

void initialiserNPC(ennemi *e, SDL_Renderer *renderer)
{
    SDL_Surface *surface_chargee;
    int ligne;
    int colonne;
    int compteur;

    surface_chargee = IMG_Load("ennemi-full.png");
    e->image = SDL_CreateTextureFromSurface(renderer, surface_chargee);
    SDL_FreeSurface(surface_chargee);

    for (ligne = 0; ligne < 8; ligne = ligne + 1)
    {
        for (colonne = 0; colonne < 4; colonne = colonne + 1)
        {
            e->images_decoupees[ligne][colonne].x = colonne * 120;
            e->images_decoupees[ligne][colonne].y = ligne * 130;
            e->images_decoupees[ligne][colonne].w = 120;
            e->images_decoupees[ligne][colonne].h = 130;
        }
    }

    // position depart ennemi 
    e->position.x = 2559;
    e->position.y = 480;
    e->position.w = 150;
    e->position.h = 200;

    e->position_min_x = 2559;
    e->position_max_x = 4454;

    e->direction             = 1;
    e->numero_image          = 0;
    e->etat                  = 0;
    e->score_vie             = 100;
    e->minuterie_touche      = 0;
    e->minuterie_attaque     = 0;
    e->animation_mort_finie  = 0;
    e->vie_affichee          = 200;
    e->vie_cible             = 200;

    //positions coeurs (es)
    e->position_monde_objets[0] = 600;
    e->position_monde_objets[1] = 1200;
    e->position_monde_objets[2] = 1800;
    e->position_monde_objets[3] = 2400;
    e->position_monde_objets[4] = 3000;
    e->position_monde_objets[5] = 3600;

    for (compteur = 0; compteur < 6; compteur = compteur + 1)
    {
        e->position_objets[compteur].x = e->position_monde_objets[compteur];
        e->position_objets[compteur].y = 430;
        e->position_objets[compteur].w = 101;
        e->position_objets[compteur].h = 88;
        e->objet_ramasse[compteur]     = 0;
    }
}

void animerNPC(ennemi *e)
{
    // etat 4 = mort 
    if (e->etat == 4)
    {
        if (e->numero_image < 3)
        {
            e->numero_image = e->numero_image + 1;
        }
        else
        {
            e->animation_mort_finie = 1;
        }

        if (e->vie_affichee > 0)
        {
            e->vie_affichee = e->vie_affichee - 2;
        }

        return;
    }

    e->numero_image = (e->numero_image + 1) % 4;

    if (e->minuterie_touche > 0)
    {
        e->minuterie_touche = e->minuterie_touche - 1;
    }

    if (e->minuterie_attaque > 0)
    {
        e->minuterie_attaque = e->minuterie_attaque - 1;
    }

    // etat 3 = touche : retour a poursuite quand minuterie finie 
    if (e->etat == 3 && e->minuterie_touche == 0)
    {
        e->etat = 1;
    }

    if (e->vie_affichee > e->vie_cible)
    {
        e->vie_affichee = e->vie_affichee - 2;
    }

    if (e->vie_affichee < e->vie_cible)
    {
        e->vie_affichee = e->vie_cible;
    }
}

void deplacerNPC(ennemi *e, SDL_Rect position_joueur)
{
    int difference_x;

    // mort ou attaqué : ne bouge pas
    if (e->etat == 4 || e->etat == 3)
    {
        return;
    }

    difference_x = e->position.x - position_joueur.x;

    // portee d attaque 
    if (difference_x > -110 && difference_x < 110)
    {
        e->etat = 2;

        if (difference_x >= 0)
        {
            e->direction = 1;
        }
        else
        {
            e->direction = 0;
        }

        if (e->position.x < e->position_min_x)
        {
            e->position.x = e->position_min_x;
        }

        if (e->position.x > e->position_max_x)
        {
            e->position.x = e->position_max_x;
        }

        return;
    }

    /* portee de poursuite */
    if (difference_x > -450 && difference_x < 450)
    {
        e->etat = 1;

        if (difference_x > 0)
        {
            e->direction  = 1;
            e->position.x = e->position.x - 5;
        }
        else
        {
            e->direction  = 0;
            e->position.x = e->position.x + 5;
        }

        if (e->position.x < e->position_min_x)
        {
            e->position.x = e->position_min_x;
        }

        if (e->position.x > e->position_max_x)
        {
            e->position.x = e->position_max_x;
        }

        return;
    }

    
    e->etat = 0;

    if (e->direction == 0)
    {
        e->position.x = e->position.x + 3;

        if (e->position.x > e->position_max_x)
        {
            e->position.x = e->position_max_x;
            e->direction  = 1;
        }
    }
    else
    {
        e->position.x = e->position.x - 3;

        if (e->position.x < e->position_min_x)
        {
            e->position.x = e->position_min_x;
            e->direction  = 0;
        }
    }
}

void afficherNPC(ennemi *e, SDL_Renderer *renderer)
{
    int ligne_sprite;
    int va_a_droite;

    va_a_droite = (e->direction == 0);

    /* ligne de sprite selon etat :
       0=marche droite  4=marche gauche
       1=attaque droite 5=attaque gauche
       2=touche droite  6=touche gauche
       3=mort droite    7=mort gauche   */

    if (e->etat == 0 || e->etat == 1)
    {
        if (va_a_droite == 1)
        {
            ligne_sprite = 0;
        }
        else
        {
            ligne_sprite = 4;
        }
    }
    else if (e->etat == 2)
    {
        if (va_a_droite == 1)
        {
            ligne_sprite = 1;
        }
        else
        {
            ligne_sprite = 5;
        }
    }
    else if (e->etat == 3)
    {
        if (va_a_droite == 1)
        {
            ligne_sprite = 2;
        }
        else
        {
            ligne_sprite = 6;
        }
    }
    else
    {
        if (va_a_droite == 1)
        {
            ligne_sprite = 3;
        }
        else
        {
            ligne_sprite = 7;
        }
    }

    /* clignotement rouge quand touche */
    if (e->minuterie_touche > 0 && (e->minuterie_touche % 4 < 2))
    {
        SDL_SetTextureColorMod(e->image, 255, 80, 80);
    }
    else
    {
        SDL_SetTextureColorMod(e->image, 255, 255, 255);
    }

    SDL_RenderCopy(renderer, e->image, &e->images_decoupees[ligne_sprite][e->numero_image], &e->position);
}

void frapper_ennemi(ennemi *e, int degats)
{
    if (e->etat == 4 || e->minuterie_touche > 0)
    {
        return;
    }

    e->score_vie = e->score_vie - degats;

    if (e->score_vie <= 0)
    {
        e->score_vie            = 0;
        e->etat                 = 4;
        e->numero_image         = 0;
        e->position.h           = 50;
        e->position.y           = 680 - 50;
    }
    else
    {
        e->etat                 = 3;
        e->minuterie_touche     = 20;
        e->numero_image         = 0;
        e->vie_affichee         = 200;
        e->vie_cible            = 0;
    }
}

int collisionBB(SDL_Rect a, SDL_Rect b)
{
    return (a.x < b.x + b.w) && (a.x + a.w > b.x) &&
           (a.y < b.y + b.h) && (a.y + a.h > b.y);
}
