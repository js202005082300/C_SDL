/*
 * Fichier entite.h : la structure Entity de ton jeu (src/structs.h), recopiée sans la SDL,
 * pour pouvoir la compiler aussi pour un processeur MIPS et pour un Arduino.
 */

#ifndef __ENTITE__H__
#define __ENTITE__H__

typedef struct str_entity Entity;

struct str_entity {
	int x, y, w, h, dx, dy;
	int health;
	int score;
	int side;
	int texID;
	Entity *next;
};

/* La même fonction écrite deux fois : en C (compter.c) et en MIPS (compter.s) */
int compter(Entity *list);
int compterRec(Entity *list);

/* Ton exercice : en C (exercice.c), puis en MIPS (exercice.s) */
int compterVivants(Entity *list);

#endif
