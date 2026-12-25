/*
 * Fichier clavier.h : touches enfoncées, pour un déplacement fluide.
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier ; suite de src/input.c et des cours 027 et 028).
 */

#ifndef __CLAVIER__H__
#define __CLAVIER__H__

#include <SDL.h>

/* Ce que le joueur demande pendant une image */
typedef struct Keys
{
	int dx, dy;			// -1, 0 ou 1
	SDL_bool fire;		// espace ou B maintenu
	SDL_bool enter;		// Entrée vient d'être enfoncée
	SDL_bool pause;		// P vient d'être enfoncée
	SDL_bool quit;		// croix de la fenêtre ou Echap
}Keys;

/* Prototypes des fonctions */
void readKeys(Keys *keys);

#endif
