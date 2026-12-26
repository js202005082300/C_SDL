# Cours : du C au langage machine, à partir de mes jeux

Chaque leçon part du code de ce dépôt et complète mes notes de [Aide-memoires](https://github.com/js202005082300/Aide-memoires) (formation de [Jason Champagne](https://github.com/jasonchampagne/FormationVideo)).

La méthode est toujours la même : **prédire, lancer, comprendre, coder soi-même, vérifier**.

||leçon|ce que j'y revois|notes de départ
-|:-|:-|:-
|:arrow_forward:|[1. Pile, pointeurs et MIPS](01_pile_pointeurs_mips/README.md)|pile, tas, `->`, registres, appel de fonction|C 008, 011, 015, 019 ; Architecture 04, 06

## Idées pour la suite

L'ordre peut changer selon mes questions.

+ 2. Le pointeur de pointeur : réparer `freeDeadEntity()` de `src/structs.c`
+ 3. Compiler proprement : préprocesseur, `.o`, édition des liens, réparer le `Makefile`
+ 4. Utiliser une bibliothèque : `-I`, `-L`, `-l`, statique ou dynamique, la SDL2
+ 5. Déboguer : gdb et Valgrind
+ 6. Le jeu : saut et gravité (dans la liste ToDo du dépôt)
+ 7. Arduino : registres de l'AVR, `volatile`, opérations sur les bits
+ 8. Un programme C sur le processeur MIPS de l'Arduino Yún
+ 9. OpenGL : une fenêtre SDL, un premier triangle

## Installer les outils

> Pas à pas complet pour Linux, avec l'envoi de mes cours : [GIT.md](GIT.md)

### Linux, ou Windows avec WSL (conseillé pour ce cours)

Sous Windows, ouvrir PowerShell en administrateur, lancer `wsl --install`, redémarrer, puis ouvrir Ubuntu.

```bash
sudo apt update
sudo apt install git build-essential gdb valgrind                       # gcc, make, débogage
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev          # les jeux
sudo apt install gcc-mips-linux-gnu qemu-user gcc-avr avr-libc          # MIPS et Arduino
```

### Windows sans WSL (les jeux seulement)

1. Installer [Git](https://git-scm.com/) et décompresser [gcc (winlibs)](https://winlibs.com/), en version Win64.
2. Ajouter son dossier `mingw64\bin` à la variable d'environnement `Path`.
3. `make` y porte le nom `mingw32-make`.

La SDL pour Windows est déjà dans ce dépôt : `include/`, `lib/` et `bin/*.dll`.

### Récupérer, compiler, exécuter

```bash
git clone https://github.com/js202005082300/C_SDL.git
cd C_SDL
make            # compiler
./prog          # exécuter, depuis ce dossier : le jeu cherche ses images dans src/gfx/
```

Si la leçon n'est pas encore sur `main` : `git switch cours/01-pile-pointeurs-mips`.
