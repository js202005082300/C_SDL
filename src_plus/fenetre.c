#include "fenetre.h"

/*
	La même chose que initSDL() (src/init.c), sans ces deux lignes :

		app->window = malloc(sizeof(app->window));			-> adresse A
		app->window = SDL_CreateWindow(...);				-> adresse B : A est écrasée, plus personne ne peut la libérer

	SDL_CreateWindow() et SDL_CreateRenderer() font déjà leur propre allocation et nous donnent l'adresse.
	Règle : un malloc() pour chaque chose que NOUS créons (ici app), jamais pour recevoir l'adresse d'un autre.
*/

/**
* Lance la SDL, crée la fenêtre et le rendu
* @param title Le titre de la fenêtre
* @return L'application, à libérer avec freeSDL()
*/
App *initWindow(const char *title)
{
	App *app = malloc(sizeof(*app));

	if(app == NULL) // à tester avant d'utiliser app->...
		SDL_ExitWithError("Probleme allocation dynamique");

	if(SDL_Init(SDL_INIT_VIDEO) != 0)
		SDL_ExitWithError("Initialisation SDL echouee");

	app->window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
	if(app->window == NULL)
		SDL_ExitWithError("Creation fenetre echouee");

	app->renderer = SDL_CreateRenderer(app->window, -1, SDL_RENDERER_SOFTWARE);
	if(app->renderer == NULL)
		SDL_ExitWithError("Creation rendu echouee");

	return app;
}
