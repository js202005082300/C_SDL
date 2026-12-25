/*
 * Fichier test_exercice.c : vérifie compterVivants(), en C ou en MIPS.
 */

#include <stdio.h>
#include <stdlib.h>

#include "entite.h"

#define TAILLE 4

static int verifier(const char *nom, Entity *list, int attendu)
{
	int obtenu = compterVivants(list);

	printf("[%s] %s : attendu %d, obtenu %d\n", obtenu == attendu ? " OK " : "RATE", nom, attendu, obtenu);

	return obtenu != attendu;
}

int main(void)
{
	/* Ici les entités sont dans un tableau sur la pile : pour la liste, seule l'adresse compte. */
	Entity e[TAILLE] = {{0}};
	int erreurs = 0;

	for(int i = 0 ; i < TAILLE ; i++)
	{
		e[i].health = 100;
		e[i].next = (i < TAILLE - 1) ? &e[i + 1] : NULL;
	}

	erreurs += verifier("liste vide", NULL, 0);
	erreurs += verifier("tous vivants", e, 4);

	e[0].health = 0;
	erreurs += verifier("la tete est morte", e, 3);

	e[3].health = -5;
	erreurs += verifier("sante negative en queue", e, 2);

	e[1].health = e[2].health = 0;
	erreurs += verifier("tous morts", e, 0);

	return erreurs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
