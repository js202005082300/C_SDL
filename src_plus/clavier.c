#include "clavier.h"

/*
	Dans src/input.c, le vaisseau avance à chaque évènement SDL_KEYDOWN : il fait un pas, attend, puis répète.
	Ici, deux lectures différentes :
		- les évènements, pour ce qui arrive une seule fois (pause, entrée, quitter) ;
		- l'état du clavier, pour ce qui dure (se déplacer, tirer).
*/

/**
* Lit le clavier
* @param keys L'adresse de la structure à remplir
*/
void readKeys(Keys *keys)
{
	SDL_Event event;

	/* #1# Les évènements. */
	keys->enter = SDL_FALSE;
	keys->pause = SDL_FALSE;
	keys->quit = SDL_FALSE;

	while(SDL_PollEvent(&event))
	{
		switch(event.type)
		{
			case SDL_KEYDOWN:
				if(event.key.repeat != 0) // touche restée enfoncée : déjà comptée
					break;
				if(event.key.keysym.sym == SDLK_RETURN)
					keys->enter = SDL_TRUE;
				if(event.key.keysym.sym == SDLK_p)
					keys->pause = SDL_TRUE;
				if(event.key.keysym.sym == SDLK_ESCAPE)
					keys->quit = SDL_TRUE;
				break;

			case SDL_QUIT:
				keys->quit = SDL_TRUE;
				break;

			default:
				break;
		}
	}

	/* #2# L'état du clavier : la SDL donne un pointeur vers SON tableau, une case par touche (1 = enfoncée).
		const : on peut lire ce tableau, pas le modifier. Il n'est pas à nous, donc pas de free(). */
	const Uint8 *state = SDL_GetKeyboardState(NULL);

	keys->dx = state[SDL_SCANCODE_RIGHT] - state[SDL_SCANCODE_LEFT];
	keys->dy = state[SDL_SCANCODE_DOWN] - state[SDL_SCANCODE_UP];
	keys->fire = (state[SDL_SCANCODE_SPACE] || state[SDL_SCANCODE_B]) ? SDL_TRUE : SDL_FALSE;
}
