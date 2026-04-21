#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "joueur.h"
#include "ennemi.h"
#include "bg.h"

int main(int argc, char *argv[])
{
    SDL_Window   *fenetre  = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Event     evenement;

    SDL_Texture *image_coeurs = NULL;
    SDL_Texture *image_sang   = NULL;
    SDL_Texture *image_objet  = NULL;

    SDL_Surface *surface_chargee  = NULL;
    SDL_Surface *surface_texte    = NULL;
    SDL_Texture *image_texte      = NULL;
    SDL_Rect     position_texte;

    TTF_Font *police = NULL;

    perso  joueur;
    ennemi ennemi1;
    BG     fond;

    //etat du jeu : 0=en cours  1=niveau fini  2=game over 
    int etat_jeu        = 0;
    int joueur_mort     = 0;
    int ennemi_mort     = 0;
    int sang_visible    = 0;
    int sang_alpha      = 0;
    int acceleration    = 0;
    int deceleration    = 0;
    int saut_appuye     = 0;
    int continuer       = 1;
    int duree           = 16;
    int compteur        = 0;
    int ligne_coeur     = 0;
    int portion_remplie = 0;

    char texte_affiche[32];
    SDL_Color couleur_blanc;
    SDL_Color couleur_rouge;
    SDL_Rect  rectangle_fond_barre;
    SDL_Rect  rectangle_vie_barre;
    SDL_Rect  rectangle_sang;
    SDL_Rect  rectangle_overlay;
    SDL_Rect  rectangle_coeur_source;
    SDL_Rect  rectangle_coeur_destination;

    couleur_blanc.r = 255; couleur_blanc.g = 255; couleur_blanc.b = 255; couleur_blanc.a = 255;
    couleur_rouge.r = 220; couleur_rouge.g = 20;  couleur_rouge.b = 20;  couleur_rouge.a = 255;

    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    TTF_Init();

    fenetre  = SDL_CreateWindow("Jeu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 968, 0);
    renderer = SDL_CreateRenderer(fenetre, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    police = TTF_OpenFont("Roboto-VariableFont_wdth,wght.ttf", 36);

    surface_chargee = IMG_Load("sprite-vie-nobg.png");
    image_coeurs    = SDL_CreateTextureFromSurface(renderer, surface_chargee);
    SDL_FreeSurface(surface_chargee);

    surface_chargee = IMG_Load("blood.png");
    image_sang      = SDL_CreateTextureFromSurface(renderer, surface_chargee);
    SDL_FreeSurface(surface_chargee);

    surface_chargee = IMG_Load("ES-vie-nobg.png");
    image_objet     = SDL_CreateTextureFromSurface(renderer, surface_chargee);
    SDL_FreeSurface(surface_chargee);

    initialiserPerso(&joueur, renderer);
    initialiserFond(&fond, renderer);
    initialiserNPC(&ennemi1, renderer);

    while (continuer)
    {
        /* ======== DESSIN ======== */

        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderClear(renderer);

        afficherFond(&fond, renderer);

        /* objets a ramasser */
        if (image_objet != NULL)
        {
            Uint32 temps_actuel = SDL_GetTicks();
            int transparence = 180 + (int)(75.0 * SDL_sin((double)temps_actuel / 300.0));

            if (transparence > 255)
            {
                transparence = 255;
            }

            SDL_SetTextureAlphaMod(image_objet, (Uint8)transparence);

            for (compteur = 0; compteur < 6; compteur = compteur + 1)
            {
                if (ennemi1.objet_ramasse[compteur] == 0)
                {
                    SDL_RenderCopy(renderer, image_objet, NULL, &ennemi1.position_objets[compteur]);
                }
            }

            SDL_SetTextureAlphaMod(image_objet, 255);
        }

        afficherNPC(&ennemi1, renderer);

        if (joueur_mort == 0)
        {
            afficherPerso(&joueur, renderer);
        }

        //barre de vie de l ennemi 
        if (ennemi_mort == 0)
        {
            portion_remplie = (ennemi1.vie_affichee * 80) / 200;

            SDL_SetRenderDrawColor(renderer, 60, 0, 0, 220);
            rectangle_fond_barre.x = ennemi1.position.x + ennemi1.position.w / 2 - 40;
            rectangle_fond_barre.y = ennemi1.position.y - 16;
            rectangle_fond_barre.w = 80;
            rectangle_fond_barre.h = 8;
            SDL_RenderFillRect(renderer, &rectangle_fond_barre);

            if (portion_remplie > 0)
            {
                SDL_SetRenderDrawColor(renderer, 210, 0, 0, 255);
                rectangle_vie_barre.x = rectangle_fond_barre.x;
                rectangle_vie_barre.y = rectangle_fond_barre.y;
                rectangle_vie_barre.w = portion_remplie;
                rectangle_vie_barre.h = 8;
                SDL_RenderFillRect(renderer, &rectangle_vie_barre);
            }

            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 180);
            SDL_RenderDrawRect(renderer, &rectangle_fond_barre);
        }

        //joueur mort+image sang
        if (joueur_mort == 1 && sang_visible == 1 && image_sang != NULL)
        {
            rectangle_sang.x = joueur.position.x + joueur.position.w / 2 - 180;
            rectangle_sang.y = joueur.position.y + joueur.position.h / 2 - 180;
            rectangle_sang.w = 360;
            rectangle_sang.h = 360;
            SDL_SetTextureAlphaMod(image_sang, (Uint8)sang_alpha);
            SDL_RenderCopy(renderer, image_sang, NULL, &rectangle_sang);
        }

        //affichage joueur : nom, score de vie, statut
        if (police != NULL)
        {
            surface_texte = TTF_RenderText_Blended(police, "JOUEUR", couleur_blanc);
            if (surface_texte != NULL)
            {
                image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
                position_texte.x = 30;
                position_texte.y = 20;
                position_texte.w = surface_texte->w;
                position_texte.h = surface_texte->h;
                SDL_RenderCopy(renderer, image_texte, NULL, &position_texte);
                SDL_DestroyTexture(image_texte);
                SDL_FreeSurface(surface_texte);
            }

            snprintf(texte_affiche, sizeof(texte_affiche), "SCORE: %d", joueur.score_vie);
            surface_texte = TTF_RenderText_Blended(police, texte_affiche, couleur_blanc);
            if (surface_texte != NULL)
            {
                image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
                position_texte.x = 30;
                position_texte.y = 60;
                position_texte.w = surface_texte->w;
                position_texte.h = surface_texte->h;
                SDL_RenderCopy(renderer, image_texte, NULL, &position_texte);
                SDL_DestroyTexture(image_texte);
                SDL_FreeSurface(surface_texte);
            }

            if (joueur_mort == 1)
            {
                snprintf(texte_affiche, sizeof(texte_affiche), "MORT");
            }
            else if (joueur.score_vie <= 20)
            {
                snprintf(texte_affiche, sizeof(texte_affiche), "BLESSE");
            }
            else
            {
                snprintf(texte_affiche, sizeof(texte_affiche), "VIVANT");
            }

            surface_texte = TTF_RenderText_Blended(police, texte_affiche, couleur_blanc);
            if (surface_texte != NULL)
            {
                image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
                position_texte.x = 30;
                position_texte.y = 100;
                position_texte.w = surface_texte->w;
                position_texte.h = surface_texte->h;
                SDL_RenderCopy(renderer, image_texte, NULL, &position_texte);
                SDL_DestroyTexture(image_texte);
                SDL_FreeSurface(surface_texte);
            }
        }

        /* coeurs joueur */
        if (image_coeurs != NULL)
        {
            if (joueur.score_vie > 80)
            {
                ligne_coeur = 0;
            }
            else if (joueur.score_vie > 60)
            {
                ligne_coeur = 1;
            }
            else if (joueur.score_vie > 40)
            {
                ligne_coeur = 2;
            }
            else if (joueur.score_vie > 20)
            {
                ligne_coeur = 3;
            }
            else
            {
                ligne_coeur = 4;
            }

            for (compteur = 0; compteur < 5; compteur = compteur + 1)
            {
                rectangle_coeur_source.x = compteur * 104;
                rectangle_coeur_source.y = ligne_coeur * 96;
                rectangle_coeur_source.w = 104;
                rectangle_coeur_source.h = 96;

                rectangle_coeur_destination.x = 30 + compteur * 40;
                rectangle_coeur_destination.y = 140;
                rectangle_coeur_destination.w = 36;
                rectangle_coeur_destination.h = 32;

                SDL_RenderCopy(renderer, image_coeurs, &rectangle_coeur_source, &rectangle_coeur_destination);
            }
        }

        /* ---- affichage ennemi : nom, score de vie, statut ---- */
        if (police != NULL)
        {
            surface_texte = TTF_RenderText_Blended(police, "ENNEMI", couleur_blanc);
            if (surface_texte != NULL)
            {
                image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
                position_texte.x = 1280 - 230;
                position_texte.y = 20;
                position_texte.w = surface_texte->w;
                position_texte.h = surface_texte->h;
                SDL_RenderCopy(renderer, image_texte, NULL, &position_texte);
                SDL_DestroyTexture(image_texte);
                SDL_FreeSurface(surface_texte);
            }

            snprintf(texte_affiche, sizeof(texte_affiche), "SCORE: %d", ennemi1.score_vie);
            surface_texte = TTF_RenderText_Blended(police, texte_affiche, couleur_blanc);
            if (surface_texte != NULL)
            {
                image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
                position_texte.x = 1280 - 230;
                position_texte.y = 60;
                position_texte.w = surface_texte->w;
                position_texte.h = surface_texte->h;
                SDL_RenderCopy(renderer, image_texte, NULL, &position_texte);
                SDL_DestroyTexture(image_texte);
                SDL_FreeSurface(surface_texte);
            }

            if (ennemi_mort == 1)
            {
                snprintf(texte_affiche, sizeof(texte_affiche), "MORT");
            }
            else if (ennemi1.score_vie <= 20)
            {
                snprintf(texte_affiche, sizeof(texte_affiche), "BLESSE");
            }
            else
            {
                snprintf(texte_affiche, sizeof(texte_affiche), "VIVANT");
            }

            surface_texte = TTF_RenderText_Blended(police, texte_affiche, couleur_blanc);
            if (surface_texte != NULL)
            {
                image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
                position_texte.x = 1280 - 230;
                position_texte.y = 100;
                position_texte.w = surface_texte->w;
                position_texte.h = surface_texte->h;
                SDL_RenderCopy(renderer, image_texte, NULL, &position_texte);
                SDL_DestroyTexture(image_texte);
                SDL_FreeSurface(surface_texte);
            }
        }

        /* coeurs ennemi */
        if (image_coeurs != NULL)
        {
            if (ennemi1.score_vie > 80)
            {
                ligne_coeur = 0;
            }
            else if (ennemi1.score_vie > 60)
            {
                ligne_coeur = 1;
            }
            else if (ennemi1.score_vie > 40)
            {
                ligne_coeur = 2;
            }
            else if (ennemi1.score_vie > 20)
            {
                ligne_coeur = 3;
            }
            else
            {
                ligne_coeur = 4;
            }

            for (compteur = 0; compteur < 5; compteur = compteur + 1)
            {
                rectangle_coeur_source.x = compteur * 104;
                rectangle_coeur_source.y = ligne_coeur * 96;
                rectangle_coeur_source.w = 104;
                rectangle_coeur_source.h = 96;

                rectangle_coeur_destination.x = 1280 - 230 + compteur * 40;
                rectangle_coeur_destination.y = 140;
                rectangle_coeur_destination.w = 36;
                rectangle_coeur_destination.h = 32;

                SDL_RenderCopy(renderer, image_coeurs, &rectangle_coeur_source, &rectangle_coeur_destination);
            }
        }

        /* numero du niveau */
        if (police != NULL)
        {
            snprintf(texte_affiche, sizeof(texte_affiche), "NIVEAU %d", fond.niveau);
            surface_texte = TTF_RenderText_Blended(police, texte_affiche, couleur_blanc);
            if (surface_texte != NULL)
            {
                image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
                position_texte.x = 1280 / 2 - surface_texte->w / 2;
                position_texte.y = 20;
                position_texte.w = surface_texte->w;
                position_texte.h = surface_texte->h;
                SDL_RenderCopy(renderer, image_texte, NULL, &position_texte);
                SDL_DestroyTexture(image_texte);
                SDL_FreeSurface(surface_texte);
            }
        }

        /* overlays de fin */
        if (etat_jeu == 1)
        {
            SDL_Event evenement_vide;
            evenement_vide.type = 0;
            menu_niveau_fini(renderer, police, &evenement_vide);
        }
        else if (etat_jeu == 2)
        {
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 140);
            rectangle_overlay.x = 0;
            rectangle_overlay.y = 0;
            rectangle_overlay.w = 1280;
            rectangle_overlay.h = 968;
            SDL_RenderFillRect(renderer, &rectangle_overlay);

            if (police != NULL)
            {
                surface_texte = TTF_RenderText_Blended(police, "VOUS ETES MORT", couleur_rouge);
                if (surface_texte != NULL)
                {
                    image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
                    position_texte.x = 1280 / 2 - surface_texte->w / 2;
                    position_texte.y = 968 / 2 - 40;
                    position_texte.w = surface_texte->w;
                    position_texte.h = surface_texte->h;
                    SDL_RenderCopy(renderer, image_texte, NULL, &position_texte);
                    SDL_DestroyTexture(image_texte);
                    SDL_FreeSurface(surface_texte);
                }
            }
        }
        else if (etat_jeu == 0 && ennemi_mort == 1 && ennemi1.animation_mort_finie == 1 && fond.niveau == 2)
        {
            if (police != NULL)
            {
                surface_texte = TTF_RenderText_Blended(police, "VICTOIRE !", couleur_blanc);
                if (surface_texte != NULL)
                {
                    image_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
                    position_texte.x = 1280 / 2 - surface_texte->w / 2;
                    position_texte.y = 968 / 2 - 40;
                    position_texte.w = surface_texte->w;
                    position_texte.h = surface_texte->h;
                    SDL_RenderCopy(renderer, image_texte, NULL, &position_texte);
                    SDL_DestroyTexture(image_texte);
                    SDL_FreeSurface(surface_texte);
                }
            }
        }

        SDL_RenderPresent(renderer);

        /* ======== LOGIQUE ======== */

        if (etat_jeu == 0 && joueur_mort == 0)
        {
            if (acceleration == 1)
            {
                joueur.acceleration = joueur.acceleration + 0.005;
            }

            if (deceleration == 1)
            {
                joueur.acceleration = joueur.acceleration - 0.01;
            }

            joueur.acceleration = joueur.acceleration - 0.001;

            if (joueur.acceleration < 0)
            {
                joueur.acceleration = 0;
            }

            animerPerso(&joueur);

            /* gravite */
            if (joueur.en_saut == 0)
            {
                joueur.vitesse_saut = joueur.vitesse_saut + 15;
                joueur.sol          = 480;
            }

            if (saut_appuye == 1)
            {
                saut(&joueur);
            }

            joueur.position.y   = joueur.position.y + (int)joueur.vitesse_saut;
            joueur.vitesse_saut = joueur.vitesse_saut + 10;

            if (joueur.position.y >= joueur.sol)
            {
                joueur.position.y   = joueur.sol;
                joueur.vitesse_saut = 0;
                joueur.en_saut      = 0;
            }

            /* deplacement vers la droite */
            if (joueur.direction == 1)
            {
                if (joueur.position.x < 1280 - 400)
                {
                    deplacerJoueur(&joueur, duree);
                    animerPerso(&joueur);
                }
                else
                {
                    defilement(&fond, 1, 15);
                    joueur.position.x = 1280 - 400;

                    ennemi1.position.x    = ennemi1.position.x    - 15;
                    ennemi1.position_min_x = ennemi1.position_min_x - 15;
                    ennemi1.position_max_x = ennemi1.position_max_x - 15;

                    for (compteur = 0; compteur < 6; compteur = compteur + 1)
                    {
                        if (ennemi1.objet_ramasse[compteur] == 0)
                        {
                            ennemi1.position_objets[compteur].x = ennemi1.position_objets[compteur].x - 15;
                        }
                    }
                }
            }

            /* deplacement vers la gauche */
            if (joueur.direction == -1)
            {
                if (joueur.position.x > 400 || fond.camera_x == 0)
                {
                    deplacerJoueur(&joueur, duree);
                }
                else
                {
                    defilement(&fond, 0, 15);
                    joueur.position.x = 400;

                    ennemi1.position.x    = ennemi1.position.x    + 15;
                    ennemi1.position_min_x = ennemi1.position_min_x + 15;
                    ennemi1.position_max_x = ennemi1.position_max_x + 15;

                    for (compteur = 0; compteur < 6; compteur = compteur + 1)
                    {
                        if (ennemi1.objet_ramasse[compteur] == 0)
                        {
                            ennemi1.position_objets[compteur].x = ennemi1.position_objets[compteur].x + 15;
                        }
                    }
                }
            }

            //deplacement ennemi 
            if (ennemi_mort == 0)
            {
                deplacerNPC(&ennemi1, joueur.position);
                animerNPC(&ennemi1);
            }
            else if (ennemi1.animation_mort_finie == 0)
            {
                animerNPC(&ennemi1);
            }

            // joueur frappe l ennemi 
            if (ennemi_mort == 0 && joueur.en_attaque == 1 && collisionBB(joueur.position, ennemi1.position))
            {
                frapper_ennemi(&ennemi1, 20);

                if (ennemi1.score_vie <= 0)
                {
                    ennemi_mort = 1;

                    if (fond.niveau == 1)
                    {
                        etat_jeu = 1;
                    }
                }
            }

            // ennemi attaque 
            if (ennemi1.etat == 2 && ennemi1.minuterie_attaque == 0 && collisionBB(joueur.position, ennemi1.position))
            {
                if (joueur.minuterie_touche <= 0)
                {
                    joueur.score_vie        = joueur.score_vie - 20;

                    if (joueur.score_vie < 0)
                    {
                        joueur.score_vie = 0;
                    }

                    joueur.minuterie_touche = 35;
                    joueur.vie_affichee     = 200;
                    joueur.vie_cible        = 0;
                }

                ennemi1.minuterie_attaque = 50;

                if (joueur.score_vie <= 0)
                {
                    joueur_mort  = 1;
                    sang_visible = 1;
                    sang_alpha   = 0;
                    etat_jeu     = 2;
                }
            }

            //ramasser les objets 
            for (compteur = 0; compteur < 6; compteur = compteur + 1)
            {
                if (ennemi1.objet_ramasse[compteur] == 0 && collisionBB(joueur.position, ennemi1.position_objets[compteur]))
                {
                    ennemi1.objet_ramasse[compteur] = 1;

                    if (joueur.score_vie < 100)
                    {
                        joueur.score_vie = joueur.score_vie + 20;

                        if (joueur.score_vie > 100)
                        {
                            joueur.score_vie = 100;
                        }

                        joueur.vie_affichee = (joueur.score_vie * 200) / 100;
                        joueur.vie_cible    = joueur.vie_affichee;
                    }
                }
            }

            if (sang_visible == 1 && sang_alpha < 220)
            {
                sang_alpha = sang_alpha + 5;
            }
        }

        //evenement

        while (SDL_PollEvent(&evenement))
        {
            if (evenement.type == SDL_QUIT)
            {
                continuer = 0;
            }

            if (evenement.type == SDL_KEYDOWN && evenement.key.keysym.sym == SDLK_ESCAPE)
            {
                continuer = 0;
            }

            //passage niveau 2
            if (etat_jeu == 1)
            {
                if (menu_niveau_fini(renderer, police, &evenement) == 1)
                {
                    SDL_DestroyTexture(ennemi1.image);

                    fond.niveau   = 2;
                    fond.camera_x = 0;
                    fond.camera_y = 0;

                    initialiserNPC(&ennemi1, renderer);

                    ennemi_mort  = 0;
                    joueur_mort  = 0;
                    sang_visible = 0;
                    sang_alpha   = 0;

                    joueur.score_vie        = 100;
                    joueur.minuterie_touche = 0;
                    joueur.vie_affichee     = 200;
                    joueur.vie_cible        = 200;

                    etat_jeu = 0;
                }

                continue;
            }

            if (etat_jeu == 0 && joueur_mort == 0)
            {
                if (evenement.type == SDL_KEYDOWN)
                {
                    if (evenement.key.keysym.sym == SDLK_RIGHT)
                    {
                        joueur.direction = 1;
                        joueur.vitesse   = 6;
                    }

                    if (evenement.key.keysym.sym == SDLK_LEFT)
                    {
                        joueur.direction = -1;
                        joueur.vitesse   = 6;
                    }

                    if (evenement.key.keysym.sym == SDLK_UP)
                    {
                        saut_appuye = 1;
                    }

                    if (evenement.key.keysym.sym == SDLK_SPACE)
                    {
                        attaquer(&joueur);
                    }

                    if (evenement.key.keysym.sym == SDLK_a)
                    {
                        acceleration     = 1;
                        joueur.vitesse   = 12;
                    }

                    if (evenement.key.keysym.sym == SDLK_z)
                    {
                        deceleration     = 1;
                        joueur.vitesse   = 3;
                    }
                }

                if (evenement.type == SDL_KEYUP)
                {
                    if (evenement.key.keysym.sym == SDLK_RIGHT)
                    {
                        joueur.direction = 0;
                        joueur.vitesse   = 0;
                    }

                    if (evenement.key.keysym.sym == SDLK_LEFT)
                    {
                        joueur.direction = 0;
                        joueur.vitesse   = 0;
                    }

                    if (evenement.key.keysym.sym == SDLK_UP)
                    {
                        saut_appuye = 0;
                    }

                    if (evenement.key.keysym.sym == SDLK_a)
                    {
                        acceleration   = 0;
                        joueur.vitesse = 6;
                    }

                    if (evenement.key.keysym.sym == SDLK_z)
                    {
                        deceleration   = 0;
                        joueur.vitesse = 6;
                    }
                }
            }
        }
    }

    /* ======== NETTOYAGE ======== */

    SDL_DestroyTexture(ennemi1.image);
    SDL_DestroyTexture(joueur.image);
    SDL_DestroyTexture(fond.image_fond1);
    SDL_DestroyTexture(fond.image_fond2);
    SDL_DestroyTexture(image_coeurs);
    SDL_DestroyTexture(image_sang);

    if (image_objet != NULL)
    {
        SDL_DestroyTexture(image_objet);
    }

    if (police != NULL)
    {
        TTF_CloseFont(police);
    }

    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(fenetre);
    IMG_Quit();
    SDL_Quit();

    return 0;
}

