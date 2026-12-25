/*
 * Fichier affichage.h : le bandeau (score, vies) et les écrans titre, pause et fin.
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier).
 */

#ifndef __AFFICHAGE__H__
#define __AFFICHAGE__H__

#include "partie.h"
#include "texte.h"

/* Prototypes des fonctions */
SDL_Texture **initTexturesPlus(SDL_Renderer *renderer, SDL_Window *window);
void freeTexturesPlus(SDL_Texture **textures);
void drawBanner(Game *game, SDL_Renderer *renderer, SDL_Texture **textures, Fonts *fonts);
void drawScreen(Game *game, SDL_Renderer *renderer, SDL_Texture **textures, Fonts *fonts);

#endif
