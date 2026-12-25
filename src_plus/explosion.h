/*
 * Fichier explosion.h : éclats quand un vaisseau est touché.
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier ; même liste chainée que Entity).
 */

#ifndef __EXPLOSION__H__
#define __EXPLOSION__H__

#include <SDL.h>

typedef struct str_particle Particle;

struct str_particle {
	int x, y, dx, dy;
	int life;		// nombre d'images avant de disparaître
	Particle *next;
};

/* Prototypes des fonctions */
void addExplosion(Particle **list, int x, int y, int number);
void drawParticles(SDL_Renderer *renderer, Particle **list);
void clearParticles(Particle **list);

#endif
