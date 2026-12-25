/*
 * Fichier partie.h : toute la partie dans une seule structure, et ce qui s'y passe à chaque image.
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier ; suite des variables de main() dans src/main.c).
 */

#ifndef __PARTIE__H__
#define __PARTIE__H__

#include "../src/init.h"
#include "../src/draw.h"
#include "../src/structs.h"
#include "../src/util.h"
#include "clavier.h"
#include "liste.h"
#include "explosion.h"
#include "score.h"

/* Réglages : une image dure 16 ms, donc 60 images = 1 seconde environ */
#define LIVES			3		// vies au départ
#define LIVES_MAX		5
#define SHIP_SPEED		6		// pixels par image
#define FIRE_DELAY		12		// images entre deux tirs
#define ALIEN_DELAY		30		// images entre deux tirs ennemis
#define SHIELD_TIME		120		// images sans danger après avoir été touché
#define DOUBLE_TIME		600		// durée du double tir
#define LEVEL_POINTS	10		// points pour monter d'un niveau
#define BOSS_POINTS		25		// un chef tous les 25 points

/* L'écran en cours */
typedef enum
{
	TITLE,		//0
	PLAY,		//1
	PAUSE,		//2
	GAME_OVER	//3
}Screen;

typedef struct Game
{
	Screen screen;

	/* Les mêmes listes que dans src/main.c */
	Entity *player;
	Entity *bullets;
	Entity *enemies;
	Entity *alienBullets;

	/* Nouveautés */
	Entity *bonus;
	Entity *boss;			// NULL quand il n'y a pas de chef
	Particle *particles;

	int score, best, level;
	int nextBoss;			// score où le prochain chef arrive

	/* Compteurs d'images : ils descendent jusqu'à 0 */
	int enemyTimer, fireTimer, alienTimer, shieldTimer, doubleTimer;
}Game;

/* Prototypes des fonctions */
Game *initGame(void);
void startGame(Game *game);
void clearGame(Game *game);
void freeGame(Game *game);

void updateGame(Game *game, Keys *keys, SDL_Renderer *renderer, SDL_Texture **textures);
void movePlayer(Entity *player, Keys *keys);
void firePlayer(Game *game);
void addEnemy(Game *game);
void fireAliens(Game *game);
void addAlienBullet(Entity **list, Entity *alien);
void killEnemies(Game *game);
void hurtPlayer(Game *game);
SDL_bool touch(Entity *a, Entity *b);

#endif
