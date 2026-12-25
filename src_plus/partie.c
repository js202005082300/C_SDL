#include "partie.h"
#include "bonus.h"
#include "chef.h"

/**
* Crée une partie, sur l'écran titre
* @return L'adresse de la partie, à libérer avec freeGame()
*/
Game *initGame(void)
{
	/* calloc = malloc + tout à zéro : les listes valent NULL et les compteurs 0. */
	Game *game = calloc(1, sizeof(*game));

	if(game == NULL)
		SDL_ExitWithError("Probleme allocation dynamique");

	game->screen = TITLE;
	loadBestScore(&game->best);

	return game;
}

/*---------------------------------------------------------------------*/

/**
* Commence une nouvelle partie
* @param game La partie
*/
void startGame(Game *game)
{
	clearGame(game);

	game->player = initPlayer();			// ta fonction (src/structs.c)
	game->player->y = SCREEN_HEIGHT / 2;
	game->player->health = LIVES;			// la santé devient le nombre de vies

	game->score = 0;
	game->level = 1;
	game->nextBoss = BOSS_POINTS;
	game->enemyTimer = 60;
	game->fireTimer = 0;
	game->alienTimer = 0;
	game->shieldTimer = 0;
	game->doubleTimer = 0;
	game->screen = PLAY;
}

/*---------------------------------------------------------------------*/

/**
* Libère tout ce qui est à l'écran, mais garde la partie (et le meilleur score)
* @param game La partie
*/
void clearGame(Game *game)
{
	/* & : on donne l'adresse du champ, pour que la fonction puisse le mettre à NULL. */
	clearEntities(&game->player);
	clearEntities(&game->bullets);
	clearEntities(&game->enemies);
	clearEntities(&game->alienBullets);
	clearEntities(&game->bonus);
	clearEntities(&game->boss);
	clearParticles(&game->particles);
}

/*---------------------------------------------------------------------*/

/**
* Libère la partie
* @param game La partie
*/
void freeGame(Game *game)
{
	clearGame(game);
	free(game);
}

/*---------------------------------------------------------------------*/

/**
* Une image de jeu : bouger, tirer, dessiner, toucher, nettoyer
* @param game La partie
* @param keys Les touches
* @param renderer, textures Pour tes fonctions de dessin
*/
void updateGame(Game *game, Keys *keys, SDL_Renderer *renderer, SDL_Texture **textures)
{
	/* #1# Les compteurs. */
	int *timers[] = {&game->enemyTimer, &game->fireTimer, &game->alienTimer, &game->shieldTimer, &game->doubleTimer};
	for(int i = 0; i < 5; i++)		// un tableau de pointeurs : une seule boucle change cinq champs
		if(*timers[i] > 0)
			(*timers[i])--;

	/* #2# Le joueur. */
	movePlayer(game->player, keys);
	if(keys->fire && game->fireTimer == 0)
		firePlayer(game);

	/* #3# Les ennemis : ils laissent la place quand le chef est là. */
	if(game->boss == NULL && game->score >= game->nextBoss)
		addBoss(game);
	if(game->boss == NULL && game->enemyTimer == 0)
		addEnemy(game);
	if((keys->dx != 0 || keys->dy != 0) && game->alienTimer == 0)
		fireAliens(game);

	/* #4# Dessiner : tes fonctions (src/draw.c) font aussi avancer les listes. */
	drawBullet(game->bullets, renderer, textures);
	drawEnemy(game->enemies, renderer, textures);
	drawAlienBullet(game->alienBullets, renderer, textures);
	drawBonus(game->bonus, renderer);
	if(game->boss != NULL)
		updateBoss(game, renderer, textures);
	if(game->shieldTimer % 10 < 5)	// le vaisseau clignote quand il est protégé
		drawPlayer(game->player, renderer, textures);
	drawParticles(renderer, &game->particles);

	/* #5# Les collisions. */
	killEnemies(game);
	takeBonus(game);
	hurtPlayer(game);

	/* #6# Nettoyer les listes : les entités mortes sont libérées. */
	removeDeadEntities(&game->bullets);
	removeDeadEntities(&game->enemies);
	removeDeadEntities(&game->alienBullets);
	removeDeadEntities(&game->bonus);
	removeDeadEntities(&game->boss);

	/* #7# Le niveau, puis la fin. */
	game->level = 1 + game->score / LEVEL_POINTS;
	if(game->player->health <= 0)
	{
		game->screen = GAME_OVER;
		if(game->score > game->best)
		{
			game->best = game->score;
			saveBestScore(game->best);
		}
	}
}

/*---------------------------------------------------------------------*/

/**
* Déplace le vaisseau sans sortir de l'écran
* @param player Le joueur
* @param keys Les touches
*/
void movePlayer(Entity *player, Keys *keys)
{
	/* tes fonctions min() et max() (src/util.c) */
	player->x = max(0, min(SCREEN_WIDTH - player->w, player->x + keys->dx * SHIP_SPEED));
	player->y = max(30, min(SCREEN_HEIGHT - player->h, player->y + keys->dy * SHIP_SPEED)); // 30 : la place du score
}

/*---------------------------------------------------------------------*/

/**
* Tire une balle, ou deux avec le bonus
* @param game La partie
*/
void firePlayer(Game *game)
{
	Entity *player = game->player;

	game->bullets = initBullet(game->bullets, &player->x, &player->y);	// ta fonction (src/structs.c)
	game->fireTimer = FIRE_DELAY;

	if(game->doubleTimer > 0)
	{
		game->bullets->y -= 14;		// initBullet() ajoute en tête : game->bullets est la balle qui vient de partir
		game->bullets = initBullet(game->bullets, &player->x, &player->y);
		game->bullets->y += 14;
	}
}

/*---------------------------------------------------------------------*/

/**
* Ajoute un ennemi, plus vite et plus souvent quand le niveau monte
* @param game La partie
*/
void addEnemy(Game *game)
{
	Entity *enemy = NULL;

	game->enemies = initEnemy(game->enemies);	// ta fonction (src/structs.c)
	enemy = game->enemies;

	enemy->y = 30 + rand() % (SCREEN_HEIGHT - 30 - enemy->h);	// tout entier dans l'écran
	enemy->dx -= game->level / 3;
	enemy->dy = 0;			// initEnemy() ne remplit pas dy : sans cette ligne, sa valeur est imprévisible

	game->enemyTimer = max(12, 30 + rand() % 60 - 4 * game->level);
}

/*---------------------------------------------------------------------*/

/**
* Ta règle (src/main.c) : quand le joueur bouge, les ennemis à sa hauteur tirent
* @param game La partie
*/
void fireAliens(Game *game)
{
	for(Entity *e = game->enemies; e != NULL; e = e->next)
		if(e->y >= game->player->y - 10 && e->y <= game->player->y + 10 && e->x > game->player->x)
		{
			addAlienBullet(&game->alienBullets, e);
			game->alienTimer = ALIEN_DELAY;
		}
}

/*---------------------------------------------------------------------*/

/**
* Ajoute une balle ennemie
* @param list L'adresse de la liste des balles ennemies
* @param alien Celui qui tire
*/
void addAlienBullet(Entity **list, Entity *alien)
{
	*list = initAlienBullet(*list, &alien->x, &alien->y);	// ta fonction (src/structs.c)
	(*list)->y = alien->y + alien->h / 2;
	(*list)->w = SIZE_BULLET;	// initAlienBullet() ne remplit pas w et h : la collision lisait n'importe quoi
	(*list)->h = SIZE_BULLET;
}

/*---------------------------------------------------------------------*/

/**
* Les ennemis touchés explosent et laissent parfois un bonus ; ceux qui sont sortis disparaissent
* @param game La partie
*/
void killEnemies(Game *game)
{
	game->score = bulletHitEnnemy(game->bullets, game->enemies, game->score);	// ta fonction (src/structs.c)

	for(Entity *e = game->enemies; e != NULL; e = e->next)
	{
		if(e->health == 0)
		{
			addExplosion(&game->particles, e->x + e->w / 2, e->y + e->h / 2, 25);
			if(rand() % 8 == 0)
				addBonus(&game->bonus, e);
		}
		else if(e->x + e->w < 0)
			e->health = 0;		// sorti à gauche : sans cela, la liste grandit sans fin
	}
}

/*---------------------------------------------------------------------*/

/**
* Le joueur perd une vie s'il touche une balle ou un vaisseau
* @param game La partie
*/
void hurtPlayer(Game *game)
{
	Entity *player = game->player;
	int before = player->health;

	if(game->shieldTimer > 0)
		return;

	player->health = bulletHitPlayer(game->alienBullets, player);	// ta fonction (src/structs.c)

	for(Entity *e = game->enemies; e != NULL && player->health == before; e = e->next)
		if(e->health > 0 && touch(e, player))
		{
			e->health = 0;
			addExplosion(&game->particles, e->x + e->w / 2, e->y + e->h / 2, 25);
			player->health--;
		}

	if(game->boss != NULL && game->boss->health > 0 && player->health == before && touch(game->boss, player))
		player->health--;

	if(player->health < before)
	{
		addExplosion(&game->particles, player->x + player->w / 2, player->y + player->h / 2, 40);
		game->shieldTimer = SHIELD_TIME;
	}
}

/*---------------------------------------------------------------------*/

/**
* Est-ce que deux entités se touchent ? (ta fonction collision(), avec des pointeurs plutôt que huit entiers)
* @param a, b Les deux entités
* @return SDL_TRUE si elles se touchent
*/
SDL_bool touch(Entity *a, Entity *b)
{
	return collision(a->x, a->y, a->w, a->h, b->x, b->y, b->w, b->h) ? SDL_TRUE : SDL_FALSE;
}
