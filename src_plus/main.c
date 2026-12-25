/*
 * 		Description: Jeu de vaisseau, version enrichie
 * 		Point de départ: src/ (jeu écrit par Samuel Jacquet en 2021-2022, inchangé)
 * 		Created: 2026-12-25 avec Claude Code
 * 		Compilation: make -f Makefile.plus
 */

#include "fenetre.h"
#include "partie.h"
#include "decor.h"
#include "texte.h"
#include "affichage.h"

#define FRAME_TIME 16	// 1000 / 60 = 16 ms par image

static void limitFPS(unsigned int limit);

int main(int argc, char *argv[])
{
	App *app = NULL;
	Fonts *fonts = NULL;
	Star *stars = NULL;
	Game *game = NULL;
	SDL_Texture **textures = NULL;
	Keys keys = {0};
	unsigned int frame_limit = 0;

	/* #1# Tout préparer. */
	srand(SDL_GetPerformanceCounter());		// sans srand(), rand() donne toujours la même partie
	app = initWindow("Jeu C/SDL");
	fonts = initFonts();
	textures = initTexturesPlus(app->renderer, app->window);
	stars = initStars(STARS_NUMBER);
	game = initGame();

	/* #2# La boucle du jeu. */
	while(!keys.quit)
	{
		frame_limit = SDL_GetTicks() + FRAME_TIME;
		readKeys(&keys);

		/* -a- Changer d'écran. */
		if(keys.enter && (game->screen == TITLE || game->screen == GAME_OVER))
			startGame(game);
		else if(keys.pause && game->screen == PLAY)
			game->screen = PAUSE;
		else if(keys.pause && game->screen == PAUSE)
			game->screen = PLAY;

		/* -b- Dessiner. */
		prepareScene(app);					// ta fonction (src/draw.c)
		if(game->screen != PAUSE)
			drawStars(app->renderer, stars, STARS_NUMBER);
		if(game->screen == PLAY)
			updateGame(game, &keys, app->renderer, textures);
		else
			drawScreen(game, app->renderer, textures, fonts);
		if(game->screen != TITLE)
			drawBanner(game, app->renderer, textures, fonts);
		presentScene(app->renderer);		// ta fonction (src/draw.c)

		/* -c- Attendre la prochaine image. */
		limitFPS(frame_limit);
	}

	/* #3# Tout libérer, dans l'ordre inverse. */
	freeGame(game);
	free(stars);
	freeTexturesPlus(textures);
	freeFonts(fonts);
	freeSDL(app);							// ta fonction (src/init.c)

	return EXIT_SUCCESS;
}

/*---------------------------------------------------------------------*/

/**
* Attend la fin de l'image (SDL_LimitFPS de tes cours, Aide-memoires/C/SDL/x64/src/m028.c)
* @param limit L'heure à laquelle l'image doit se terminer
*/
static void limitFPS(unsigned int limit)
{
	unsigned int ticks = SDL_GetTicks();

	if(limit > ticks)
		SDL_Delay(limit - ticks);
}
