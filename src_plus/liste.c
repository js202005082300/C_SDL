#include "liste.h"

/*
	Pourquoi deux étoiles (Entity **list) ?

	Dans src/structs.c, freeDeadEntity() reçoit une COPIE du pointeur de tête :
	pour changer la tête, elle doit la renvoyer   ->   bullet = freeDeadEntity(bullet, 0);

	Ici, on donne l'ADRESSE du pointeur de tête (comme inverser_nombres_3 au cours 011_pointeurs) :
	la fonction change elle-même la tête          ->   removeDeadEntities(&bullet);

		list ---> [tête] ---> [entité A | next] ---> [entité B | next] ---> NULL
		 **         *
*/

/**
* Retire et libère toutes les entités mortes (health <= 0)
* @param list L'adresse du pointeur de tête de la liste
*/
void removeDeadEntities(Entity **list)
{
	/* #1# link contient l'adresse du pointeur qui mène à l'entité en cours :
		d'abord la tête, ensuite le champ next de l'entité d'avant.
		Le premier élément n'est donc plus un cas particulier. */
	Entity **link = list;
	Entity *tmp = NULL;

	while(*link != NULL)
	{
		if((*link)->health <= 0)
		{
			/* #2# Sauver l'entité, la contourner, puis la libérer. */
			tmp = *link;
			*link = tmp->next;
			free(tmp);
		}
		else
			/* #3# Avancer : l'adresse du champ next. */
			link = &(*link)->next;
	}
}

/*---------------------------------------------------------------------*/

/**
* Vide une liste
* @param list L'adresse du pointeur de tête, qui vaudra NULL après
*/
void clearEntities(Entity **list)
{
	Entity *tmp = NULL;

	while(*list != NULL)
	{
		tmp = *list;
		*list = tmp->next;
		free(tmp);
	}
}

/*---------------------------------------------------------------------*/

/**
* Retourne la taille d'une liste
* @param list La liste (une seule étoile suffit : on ne change rien)
* @return Le nombre d'entités
*/
int entitiesLength(Entity *list)
{
	int size = 0;

	while(list != NULL)
	{
		size++;
		list = list->next;
	}

	return size;
}
