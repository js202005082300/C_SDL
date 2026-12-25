#include "chef.h"
#include "bonus.h"

/**
* Fait entrer le chef par la droite
* @param game La partie
*/
void addBoss(Game *game)
{
	Entity *boss = initEntity();	// ta fonction (src/structs.c)

	boss->x = SCREEN_WIDTH;
	boss->y = SCREEN_HEIGHT / 2 - 50;
	boss->w = 112;
	boss->h = 100;
	boss->dx = -2;
	boss->dy = 2;
	boss->health = BOSS_HEALTH + game->level;	// de plus en plus solide
	boss->score = boss->health;		// santé de départ, pour la barre
	boss->side = SIDE_ALIEN;
	boss->texID = BOSS_TEXTURE;

	game->boss = boss;
}

/*---------------------------------------------------------------------*/

/**
* Le chef avance, monte et descend, tire, et se dessine avec sa barre de santé
* @param game La partie
*/
void updateBoss(Game *game, SDL_Renderer *renderer, SDL_Texture **textures)
{
	Entity *boss = game->boss;

	/* #1# Bouger : il s'arrête à droite, puis va de haut en bas. */
	if(boss->x > SCREEN_WIDTH - boss->w - 20)
		boss->x += boss->dx;
	boss->y += boss->dy;
	if(boss->y < 40 || boss->y > SCREEN_HEIGHT - boss->h)
		boss->dy = -boss->dy;

	/* #2# Tirer : deux balles, une par aile. */
	if(game->alienTimer == 0)
	{
		addAlienBullet(&game->alienBullets, boss);
		game->alienBullets->y -= 35;
		addAlienBullet(&game->alienBullets, boss);
		game->alienBullets->y += 35;
		game->alienTimer = 45;
	}

	/* #3# Dessiner. */
	blit(renderer, textures[boss->texID], &boss->x, &boss->y);	// ta fonction (src/draw.c)
	SDL_Rect bar = {boss->x, boss->y - 10, boss->w * boss->health / boss->score, 5};
	SDL_SetRenderDrawColor(renderer, 224, 49, 49, 255);
	SDL_RenderFillRect(renderer, &bar);

	/* #4# Etre touché. */
	hitBoss(game);
}

/*---------------------------------------------------------------------*/

/**
* Chaque balle retire un point de santé au chef
* @param game La partie
*/
void hitBoss(Game *game)
{
	Entity *boss = game->boss;

	for(Entity *b = game->bullets; b != NULL && boss->health > 0; b = b->next)
		if(b->health > 0 && touch(b, boss))
		{
			b->health = 0;
			boss->health--;
			addExplosion(&game->particles, b->x, b->y, 5);
		}

	if(boss->health == 0)
	{
		addExplosion(&game->particles, boss->x + boss->w / 2, boss->y + boss->h / 2, 150);
		addBonus(&game->bonus, boss);
		game->score += BOSS_SCORE;
		game->nextBoss = game->score + BOSS_POINTS;
	}
}
