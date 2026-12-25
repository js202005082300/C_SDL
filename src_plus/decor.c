#include "decor.h"
#include "../src/init.h"

/**
* Crée un tableau dynamique d'étoiles (comme initTextures dans src/draw.c)
* @param number Le nombre d'étoiles
* @return L'adresse de la première étoile, à libérer avec free()
*/
Star *initStars(int number)
{
	Star *stars = malloc(number * sizeof(*stars));

	if(stars == NULL)
		SDL_ExitWithError("Probleme allocation dynamique");

	for(int i = 0; i < number; i++)
	{
		stars[i].x = rand() % SCREEN_WIDTH;
		stars[i].y = rand() % SCREEN_HEIGHT;
		stars[i].speed = 1 + rand() % 3;
	}

	return stars;
}

/*---------------------------------------------------------------------*/

/**
* Fait défiler et dessine les étoiles
* @param stars Le tableau
* @param number Le nombre d'étoiles
*/
void drawStars(SDL_Renderer *renderer, Star *stars, int number)
{
	/* Le même tableau, parcouru avec un pointeur : s++ avance d'une étoile entière (sizeof(Star) octets).
		stars + number est l'adresse juste après la dernière : on s'arrête avant de la lire. */
	for(Star *s = stars; s < stars + number; s++)
	{
		s->x -= s->speed;
		if(s->x < 0)
		{
			s->x = SCREEN_WIDTH;
			s->y = rand() % SCREEN_HEIGHT;
		}

		SDL_SetRenderDrawColor(renderer, 60 * s->speed, 60 * s->speed, 70 * s->speed, 255);
		SDL_RenderDrawPoint(renderer, s->x, s->y);
	}
}
