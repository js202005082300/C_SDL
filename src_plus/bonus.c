#include "bonus.h"

/**
* Ajoute un bonus à la place d'un ennemi détruit
* @param list L'adresse de la liste des bonus
* @param enemy L'ennemi
*/
void addBonus(Entity **list, Entity *enemy)
{
	Entity *bonus = initEntity();	// ta fonction (src/structs.c)

	bonus->x = enemy->x;
	bonus->y = enemy->y + enemy->h / 2 - SIZE_BONUS / 2;
	bonus->w = SIZE_BONUS;
	bonus->h = SIZE_BONUS;
	bonus->dx = -2;
	bonus->dy = 0;
	bonus->health = 1;
	bonus->score = 0;
	bonus->side = SIDE_PLAYER;
	bonus->texID = rand() % 2;		// BONUS_LIFE ou BONUS_DOUBLE

	bonus->next = *list;
	*list = bonus;
}

/*---------------------------------------------------------------------*/

/**
* Fait avancer et dessine les bonus : une croix verte (vie) ou deux barres jaunes (double tir)
* @param bonus La liste des bonus
*/
void drawBonus(Entity *bonus, SDL_Renderer *renderer)
{
	while(bonus != NULL)
	{
		bonus->x += bonus->dx;
		if(bonus->x + bonus->w < 0)
			bonus->health = 0;

		int x = bonus->x, y = bonus->y;
		SDL_Rect life[] = {{x + 6, y, 6, 18}, {x, y + 6, 18, 6}};
		SDL_Rect twice[] = {{x, y + 2, 18, 5}, {x, y + 11, 18, 5}};

		if(bonus->texID == BONUS_LIFE)
		{
			SDL_SetRenderDrawColor(renderer, 92, 201, 138, 255);
			SDL_RenderFillRects(renderer, life, 2);		// un tableau est l'adresse de sa première case
		}
		else
		{
			SDL_SetRenderDrawColor(renderer, 247, 212, 76, 255);
			SDL_RenderFillRects(renderer, twice, 2);
		}

		bonus = bonus->next;
	}
}

/*---------------------------------------------------------------------*/

/**
* Donne au joueur les bonus qu'il touche
* @param game La partie
*/
void takeBonus(Game *game)
{
	for(Entity *b = game->bonus; b != NULL; b = b->next)
	{
		if(b->health == 0 || !touch(b, game->player))
			continue;

		b->health = 0;
		if(b->texID == BONUS_LIFE)
			game->player->health = min(LIVES_MAX, game->player->health + 1);
		else
			game->doubleTimer = DOUBLE_TIME;
	}
}
