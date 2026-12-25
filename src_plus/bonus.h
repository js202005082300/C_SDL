/*
 * Fichier bonus.h : ce que laissent parfois les ennemis (une vie, ou le double tir).
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier).
 */

#ifndef __BONUS__H__
#define __BONUS__H__

#include "partie.h"

#define SIZE_BONUS 18

/* Le type de bonus, gardé dans le champ texID de l'entité */
typedef enum
{
	BONUS_LIFE,		//0 : vert, une vie
	BONUS_DOUBLE	//1 : jaune, double tir
}BonusType;

/* Prototypes des fonctions */
void addBonus(Entity **list, Entity *enemy);
void drawBonus(Entity *bonus, SDL_Renderer *renderer);
void takeBonus(Game *game);

#endif
