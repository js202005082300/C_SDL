/*
 * Fichier adresses.c : où habitent les variables ?
 * Compiler et lancer : make adresses
 */

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "entite.h"

int globale = 42;

/**
* Descend de plusieurs étages et affiche l'adresse de sa variable locale
* @param niveau Le nombre d'appels restants
*/
static void descendre(int niveau)
{
	int locale = niveau;

	printf("  descendre(%d) : &locale = %p\n", niveau, (void*)&locale);

	if(niveau > 0)
		descendre(niveau - 1);
}

int main(void)
{
	/* #1# player est sur la pile, l'entité qu'il désigne est dans le tas. */
	Entity *player = malloc(sizeof(*player));

	if(player == NULL)
	{
		fprintf(stderr, "Erreur d'allocation memoire.\n");
		return EXIT_FAILURE;
	}

	printf("PILE    &player  = %p   (la variable pointeur)\n", (void*)&player);
	printf("TAS      player  = %p   (l'entite designee)\n", (void*)player);
	printf("DONNEES &globale = %p\n", (void*)&globale);

	/* #2# La flèche -> est une addition : adresse de départ + décalage du champ. */
	printf("\nUne Entity occupe %zu octets, un pointeur %zu\n", sizeof(Entity), sizeof(player));
	printf("  x      : decalage %2zu, adresse %p\n", offsetof(Entity, x), (void*)&player->x);
	printf("  health : decalage %2zu, adresse %p\n", offsetof(Entity, health), (void*)&player->health);
	printf("  next   : decalage %2zu, adresse %p\n", offsetof(Entity, next), (void*)&player->next);

	/* #3# Chaque appel de fonction pose un nouveau cadre sur la pile. */
	printf("\nLa pile pendant une recursion :\n");
	descendre(3);

	free(player);

	return 0;
}
