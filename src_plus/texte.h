/*
 * Fichier texte.h : écrire à l'écran.
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier ; d'après src_old/write.c, même police).
 */

#ifndef __TEXTE__H__
#define __TEXTE__H__

#include <SDL.h>
#include <SDL_ttf.h>

#define FONT_PATH	"src_old/fonts/PIXEARG_.TTF"
#define FONT_SMALL	8
#define FONT_BIG	24

/* Les deux tailles de la police */
typedef struct Fonts
{
	TTF_Font *small;
	TTF_Font *big;
}Fonts;

/* Prototypes des fonctions */
Fonts *initFonts(void);
void freeFonts(Fonts *fonts);
void drawText(SDL_Renderer *renderer, TTF_Font *font, const char *text, int x, int y);
void drawTextCenter(SDL_Renderer *renderer, TTF_Font *font, const char *text, int y);

#endif
