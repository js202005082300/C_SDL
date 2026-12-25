/*
 * Fichier chef.h : le gros vaisseau qui arrive tous les BOSS_POINTS points.
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier).
 */

#ifndef __CHEF__H__
#define __CHEF__H__

#include "partie.h"

#define BOSS_SHIP		"src/gfx/red_ship-100.png"
#define BOSS_TEXTURE	TEXTURES_NUMBER		// sa case, juste après tes quatre textures
#define BOSS_HEALTH		12
#define BOSS_SCORE		10

/* Prototypes des fonctions */
void addBoss(Game *game);
void updateBoss(Game *game, SDL_Renderer *renderer, SDL_Texture **textures);
void hitBoss(Game *game);

#endif
