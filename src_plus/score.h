/*
 * Fichier score.h : le meilleur score, gardé dans un fichier.
 * Ajouté avec Claude Code le 2026-12-25 (nouveau fichier ; suite de src_old/save.c et du cours 016_fichiers).
 */

#ifndef __SCORE__H__
#define __SCORE__H__

#define SCORE_PATH "meilleur.save"

/* Prototypes des fonctions */
void loadBestScore(int *best);
void saveBestScore(int best);

#endif
