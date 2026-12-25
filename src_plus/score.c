#include "score.h"
#include <stdio.h>

/**
* Lit le meilleur score
* @param best L'adresse de l'entier à remplir : 0 si le fichier n'existe pas encore
*/
void loadBestScore(int *best)
{
	FILE *fic = fopen(SCORE_PATH, "r");

	*best = 0;
	if(fic == NULL)
		return;

	if(fscanf(fic, "%d", best) != 1) // best est déjà une adresse : pas de &
		*best = 0;
	fclose(fic);
}

/*---------------------------------------------------------------------*/

/**
* Ecrit le meilleur score
* @param best Le score (une copie suffit : on ne le change pas)
*/
void saveBestScore(int best)
{
	FILE *fic = fopen(SCORE_PATH, "w");

	if(fic == NULL)
	{
		fprintf(stderr, "Le meilleur score n'a pas pu etre enregistre.\n");
		return;
	}

	fprintf(fic, "%d", best);
	fclose(fic);
}
