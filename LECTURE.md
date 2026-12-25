# Par où recommencer la lecture

| Dossier | Qui | Quoi |
|-|-|-|
| `src/` | **Samuel, 2021-2022** | Le jeu de vaisseau. **Inchangé.** `make` le compile toujours seul. |
| `src_old/` | **Samuel, 2021** | Le jeu à niveaux (matrice, défilement, texte, sauvegarde). **Inchangé.** |
| `src_plus/` | Claude Code, décembre 2026 | Les nouveautés. Ces fichiers appellent les fonctions de `src/`. |

La branche `original-2022` garde tout le dépôt comme il était le 27 février 2022.

## Compiler et jouer

+ Le jeu d'origine : `make`, puis `./prog` (Windows : `execute.bat`)
+ Le jeu enrichi : `make -f Makefile.plus`, puis `./prog_plus` (Windows : `execute_plus.bat`)
+ Chercher les fuites : `make -f Makefile.plus valgrind`

## 1. Relire ce que tu as écrit

1. `src/structs.h` : une `Entity` et son pointeur `next`. Tout le jeu est là.
2. `src/structs.c` : créer (`initEnemy`, `initBullet`), toucher (`bulletHitEnnemy`), retirer (`freeDeadEntity`).
3. `src/draw.c` : afficher et faire avancer chaque liste.
4. `src/main.c` : la boucle.

`freeDeadEntity()` vient de `deleteElement()`, dans ton cours `019_listes` (dépôt Aide-memoires).

## 2. Lire la suite, du plus simple au plus long

| Fichier | Ce qu'il ajoute | Pointeurs à observer | Ton cours |
|-|-|-|-|
| `decor.c` | étoiles | parcourir un tableau avec `s++` | 012, 015 |
| `score.c` | record gardé dans un fichier | `fscanf(fic, "%d", best)` sans `&` | 016 |
| `clavier.c` | déplacement fluide, pause | un tableau prêté par la SDL (`const`, pas de `free`) | 027, 028 |
| `liste.c` | retirer les morts d'une liste | **le pointeur de pointeur** `Entity **` | 011, 019 |
| `explosion.c` | éclats | la même liste, avec un autre type | 019 |
| `texte.c` | écrire à l'écran | créer et détruire au même endroit | `src_old/write.c` |
| `fenetre.c` | ouvrir la fenêtre | à qui appartient une adresse | 024, 025 |
| `bonus.c` | vie, double tir | un tableau est une adresse | 012 |
| `chef.c` | gros vaisseau tous les 25 points | `NULL` = pas de chef | 014 |
| `partie.c` | tout ce qui se passe pendant une image | une structure de listes, un tableau de pointeurs | 014 |
| `affichage.c` | bandeau, titre, pause, fin | `realloc` | 015 |
| `main.c` | la boucle | libérer dans l'ordre inverse | tous |

Partout, le commentaire « ta fonction » signale un appel à ton code.

## 3. Cinq pièges trouvés dans le code d'origine

Ils sont laissés tels quels dans `src/` et `src_old/` : à corriger toi-même si tu veux t'exercer.

1. **Des champs oubliés** (`src/structs.c`). `malloc` ne met pas la mémoire à zéro. `initEnemy()` ne remplit pas `dy`, `initAlienBullet()` ne remplit pas `w` et `h` : leur valeur est imprévisible.
2. **La mauvaise taille** (`src_old/map.c`, `src_old/player.c`). `malloc(sizeof(Map*))` réserve la taille d'une adresse (8 octets), pas celle d'une `Map` (24 octets). Ton cours donnait la bonne écriture : `malloc(sizeof(*map))`.
3. **Un `malloc` écrasé** (`src/init.c`). `app->window` reçoit un `malloc`, puis `SDL_CreateWindow()` : la première adresse est perdue. Voir `fenetre.c`.
4. **La tête de liste** (`src/structs.c`). Dans `freeDeadEntity()`, une tête morte est contournée mais pas libérée. Si elle est seule dans la liste, le programme plante ; si les deux premières sont mortes, la deuxième est oubliée. Voir `liste.c`.
5. **La variable libérée trop tôt** (`src_old/game.c`). `free_player(joueur)` est appelé au début, mais `joueur->position` sert encore pendant tout le jeu.
