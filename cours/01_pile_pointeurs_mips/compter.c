/*
 * Fichier compter.c : compter les entités d'une liste, de deux façons.
 */

#include "entite.h"

/**
* Compte les entités avec une boucle
* @param list La tête de la liste
* @return Le nombre d'entités
*/
int compter(Entity *list)
{
	int n = 0;

	while(list != 0)
	{
		n++;
		list = list->next;
	}

	return n;
}

/*---------------------------------------------------------------------*/

/**
* Compte les entités par récursivité : 1 + le nombre d'entités du reste
* @param list La tête de la liste
* @return Le nombre d'entités
*/
int compterRec(Entity *list)
{
	if(list == 0)
		return 0;

	return 1 + compterRec(list->next);
}
