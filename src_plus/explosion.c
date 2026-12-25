#include "explosion.h"
#include "../src/init.h"

/**
* Ajoute des éclats en tête de liste
* @param list L'adresse du pointeur de tête
* @param x, y Le centre de l'explosion
* @param number Le nombre d'éclats
*/
void addExplosion(Particle **list, int x, int y, int number)
{
	for(int i = 0; i < number; i++)
	{
		/* #1# Créer. */
		Particle *p = malloc(sizeof(*p));
		if(p == NULL)
			SDL_ExitWithError("Probleme allocation dynamique");

		/* #2# Initialiser : tous les champs, malloc ne met pas la mémoire à zéro. */
		p->x = x;
		p->y = y;
		p->dx = rand() % 9 - 4;		// de -4 à 4
		p->dy = rand() % 9 - 4;
		p->life = 10 + rand() % 20;

		/* #3# Ajouter en tête : push_front_list() du cours 019_listes, sans return. */
		p->next = *list;
		*list = p;
	}
}

/*---------------------------------------------------------------------*/

/**
* Fait avancer et dessine les éclats, retire ceux qui sont éteints
* @param list L'adresse du pointeur de tête
*/
void drawParticles(SDL_Renderer *renderer, Particle **list)
{
	Particle **link = list;	// voir removeDeadEntities() dans liste.c
	Particle *p = NULL;

	while(*link != NULL)
	{
		p = *link;
		p->x += p->dx;
		p->y += p->dy;
		p->life--;

		if(p->life <= 0)
		{
			*link = p->next;
			free(p);
		}
		else
		{
			SDL_Rect dest = {p->x, p->y, 3, 3};
			SDL_SetRenderDrawColor(renderer, 255, 8 * p->life, 40, 255); // du jaune au rouge
			SDL_RenderFillRect(renderer, &dest);
			link = &p->next;
		}
	}
}

/*---------------------------------------------------------------------*/

/**
* Vide la liste des éclats
* @param list L'adresse du pointeur de tête
*/
void clearParticles(Particle **list)
{
	Particle *tmp = NULL;

	while(*list != NULL)
	{
		tmp = *list;
		*list = tmp->next;
		free(tmp);
	}
}
