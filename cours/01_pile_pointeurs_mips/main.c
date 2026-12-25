/*
 * Fichier main.c : fabrique une liste comme initEnemy() dans ton jeu, puis appelle
 * compter() et compterRec(). Il ne sait pas si elles sont écrites en C ou en MIPS.
 */

#include <stdio.h>
#include <stdlib.h>

#include "entite.h"

/**
* Ajoute une entité en tête de liste
* @param list La tête de la liste
* @return La nouvelle tête
*/
static Entity *ajouter(Entity *list)
{
	Entity *e = calloc(1, sizeof(*e));

	if(e == NULL)
	{
		fprintf(stderr, "Erreur d'allocation memoire.\n");
		exit(EXIT_FAILURE);
	}

	e->health = 100;
	e->next = list;

	return e;
}

int main(void)
{
	Entity *list = NULL;
	Entity *tmp = NULL;

	for(int i = 0 ; i < 5 ; i++)
		list = ajouter(list);

	printf("compter    : %d (vide : %d)\n", compter(list), compter(NULL));
	printf("compterRec : %d (vide : %d)\n", compterRec(list), compterRec(NULL));

	while(list != NULL)
	{
		tmp = list->next;
		free(list);
		list = tmp;
	}

	return 0;
}
