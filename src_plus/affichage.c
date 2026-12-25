#include "affichage.h"
#include "bonus.h"
#include "chef.h"

static void drawStill(Entity *list, SDL_Renderer *renderer, SDL_Texture **textures);

/**
* Charge tes quatre textures, puis celle du chef à la suite
* @return Le tableau de textures, à libérer avec freeTexturesPlus()
*/
SDL_Texture **initTexturesPlus(SDL_Renderer *renderer, SDL_Window *window)
{
	SDL_Texture **textures = initTextures(renderer, window);	// ta fonction (src/draw.c)

	/* realloc agrandit le tableau en gardant son contenu. Il peut le déplacer : on reprend l'adresse renvoyée.
		tmp : si realloc échoue, l'ancien tableau existe encore et son adresse n'est pas perdue. */
	SDL_Texture **tmp = realloc(textures, (TEXTURES_NUMBER + 1) * sizeof(*textures));
	if(tmp == NULL)
	{
		freeTextures(textures);
		SDL_ExitWithError("Probleme allocation dynamique");
	}
	textures = tmp;

	textures[BOSS_TEXTURE] = loadTexture(renderer, window, BOSS_SHIP);

	return textures;
}

/*---------------------------------------------------------------------*/

/**
* Libère la texture ajoutée, puis les tiennes et le tableau
* @param textures Le tableau
*/
void freeTexturesPlus(SDL_Texture **textures)
{
	SDL_DestroyTexture(textures[BOSS_TEXTURE]);
	freeTextures(textures);		// ta fonction (src/draw.c)
}

/*---------------------------------------------------------------------*/

/**
* Le bandeau du haut : vies, score, niveau, meilleur score
* @param game La partie
*/
void drawBanner(Game *game, SDL_Renderer *renderer, SDL_Texture **textures, Fonts *fonts)
{
	char buffer[50];
	SDL_Rect dest = {10, 5, 26, 19};	// le vaisseau du joueur, en plus petit

	for(int i = 0; i < game->player->health; i++)
	{
		SDL_RenderCopy(renderer, textures[game->player->texID], NULL, &dest);
		dest.x += 30;
	}

	/* snprintf : comme sprintf, mais n'écrit jamais plus loin que la fin de buffer. */
	snprintf(buffer, sizeof(buffer), "SCORE %d", game->score);
	drawText(renderer, fonts->small, buffer, 200, 8);
	snprintf(buffer, sizeof(buffer), "NIVEAU %d", game->level);
	drawText(renderer, fonts->small, buffer, 350, 8);
	snprintf(buffer, sizeof(buffer), "RECORD %d", game->best);
	drawText(renderer, fonts->small, buffer, 500, 8);
}

/*---------------------------------------------------------------------*/

/**
* Dessine une liste sans la faire avancer (pause) : tes fonctions drawBullet, drawEnemy... la déplacent
* @param list La liste
*/
static void drawStill(Entity *list, SDL_Renderer *renderer, SDL_Texture **textures)
{
	while(list != NULL)
	{
		blit(renderer, textures[list->texID], &list->x, &list->y);
		list = list->next;
	}
}

/*---------------------------------------------------------------------*/

/**
* Les écrans où rien ne bouge : titre, pause, fin
* @param game La partie
*/
void drawScreen(Game *game, SDL_Renderer *renderer, SDL_Texture **textures, Fonts *fonts)
{
	char buffer[50];

	switch(game->screen)
	{
		case TITLE:
			drawTextCenter(renderer, fonts->big, "JEU C / SDL", 130);
			drawTextCenter(renderer, fonts->small, "Entrée : jouer", 220);
			drawTextCenter(renderer, fonts->small, "Flèches : se déplacer     Espace ou B : tirer     P : pause     Echap : quitter", 250);
			snprintf(buffer, sizeof(buffer), "Record : %d", game->best);
			drawTextCenter(renderer, fonts->small, buffer, 300);
			break;

		case PAUSE:
			drawStill(game->bullets, renderer, textures);
			drawStill(game->enemies, renderer, textures);
			drawStill(game->alienBullets, renderer, textures);
			drawStill(game->boss, renderer, textures);
			drawStill(game->player, renderer, textures);
			drawTextCenter(renderer, fonts->big, "PAUSE", 200);
			break;

		case GAME_OVER:
			drawParticles(renderer, &game->particles);
			drawTextCenter(renderer, fonts->big, "PARTIE TERMINEE", 150);
			snprintf(buffer, sizeof(buffer), "Score : %d     Record : %d", game->score, game->best);
			drawTextCenter(renderer, fonts->small, buffer, 220);
			drawTextCenter(renderer, fonts->small, "Entrée : rejouer", 260);
			break;

		default:
			break;
	}
}
