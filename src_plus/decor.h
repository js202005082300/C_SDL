/*
 * Fichier decor.h : les étoiles qui défilent derrière les vaisseaux.
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier).
 */

#ifndef __DECOR__H__
#define __DECOR__H__

#include <SDL.h>

#define STARS_NUMBER 120

typedef struct Star
{
	int x, y;
	int speed;	// 1 = loin (sombre), 3 = proche (claire)
}Star;

/* Prototypes des fonctions */
Star *initStars(int number);
void drawStars(SDL_Renderer *renderer, Star *stars, int number);

#endif
