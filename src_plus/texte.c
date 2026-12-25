#include "texte.h"
#include "../src/init.h"

static TTF_Font *openFont(int size);

/**
* Lance SDL_ttf et ouvre la police dans les deux tailles
* @return Les polices, à libérer avec freeFonts()
*/
Fonts *initFonts(void)
{
	Fonts *fonts = NULL;

	if(TTF_Init() == -1)
		SDL_ExitWithError("Initialisation SDL_ttf echouee");

	fonts = malloc(sizeof(*fonts));
	if(fonts == NULL)
		SDL_ExitWithError("Probleme allocation dynamique");

	fonts->small = openFont(FONT_SMALL);
	fonts->big = openFont(FONT_BIG);

	return fonts;
}

/*---------------------------------------------------------------------*/

/**
* Ouvre la police
* @param size La taille des lettres
* @return Le pointeur vers la police
*/
static TTF_Font *openFont(int size)
{
	TTF_Font *font = TTF_OpenFont(FONT_PATH, size);

	if(font == NULL)
		SDL_ExitWithError("Chargement police echouee");

	return font;
}

/*---------------------------------------------------------------------*/

/**
* Ferme les polices et SDL_ttf
* @param fonts Les polices
*/
void freeFonts(Fonts *fonts)
{
	TTF_CloseFont(fonts->small);
	TTF_CloseFont(fonts->big);
	free(fonts);
	TTF_Quit();
}

/*---------------------------------------------------------------------*/

/**
* Ecrit un texte
* @param font La police (petite ou grande)
* @param text Le texte
* @param x, y Le coin en haut à gauche ; x = -1 pour centrer
*/
void drawText(SDL_Renderer *renderer, TTF_Font *font, const char *text, int x, int y)
{
	SDL_Color color = {0xE6, 0xED, 0xF3, 0xFF};
	SDL_Surface *surface = NULL;
	SDL_Texture *texture = NULL;

	/* #1# Texte -> surface -> texture. */
	surface = TTF_RenderUTF8_Solid(font, text, color);
	if(surface == NULL)
		SDL_ExitWithError("Creation du texte echouee");

	texture = SDL_CreateTextureFromSurface(renderer, surface);
	if(texture == NULL)
		SDL_ExitWithError("Creation texture echouee");

	/* #2# Afficher. */
	SDL_Rect dest = {x, y, surface->w, surface->h};
	if(x == -1)
		dest.x = (SCREEN_WIDTH - surface->w) / 2;
	SDL_RenderCopy(renderer, texture, NULL, &dest);

	/* #3# Libérer : ce qui est créé ici est détruit ici. */
	SDL_FreeSurface(surface);
	SDL_DestroyTexture(texture);
}

/*---------------------------------------------------------------------*/

/**
* Ecrit un texte au milieu de la largeur
*/
void drawTextCenter(SDL_Renderer *renderer, TTF_Font *font, const char *text, int y)
{
	drawText(renderer, font, text, -1, y);
}
