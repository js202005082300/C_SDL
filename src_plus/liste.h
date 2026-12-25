/*
 * Fichier liste.h : outils pour les listes chainées d'entités de src/structs.c.
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier, dans le style du cours 019_listes).
 */

#ifndef __LISTE__H__
#define __LISTE__H__

#include "../src/structs.h"

/* Prototypes des fonctions */
void removeDeadEntities(Entity **list);
void clearEntities(Entity **list);
int entitiesLength(Entity *list);

#endif
