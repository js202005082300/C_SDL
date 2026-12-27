# 1. Pile, pointeurs et MIPS

+ [La question](#la-question)
+ [1. Où habitent les variables ?](#1-où-habitent-les-variables-)
+ [2. La flèche est une addition](#2-la-flèche-est-une-addition)
+ [3. La même boucle en MIPS](#3-la-même-boucle-en-mips)
+ [4. Lire le langage machine](#4-lire-le-langage-machine)
+ [5. La pile sert à revenir](#5-la-pile-sert-à-revenir)
+ [6. Trois processeurs, un seul C](#6-trois-processeurs-un-seul-c)
+ [7. Le pont avec mon cours FCO](#7-le-pont-avec-mon-cours-fco)
+ [À moi de coder](#à-moi-de-coder)
+ [À retenir](#à-retenir)

> Notes liées : C 011 pointeurs, C 019 listes, Architecture 04 mémoire virtuelle et 06 registres.
> Cours UNamur : FCO (IHDCB142), chapitre 2 ; TP 1 et 2.

## La question

Cette ligne est partout dans mon jeu (`src/structs.c`, `src/draw.c`) :

```c
e = e->next;
```

**Que fait vraiment le processeur quand il l'exécute ?** À la fin de la leçon, je peux répondre au bit près.

|fichier|rôle|
|-|-|
|`entite.h`|mon `Entity`, sans la SDL|
|`adresses.c`|montre la pile, le tas et les décalages|
|`compter.c`, `compter.s`|la même fonction en C et en MIPS|
|`spim_compter.s`|la même leçon pour SPIM et QtSpim|
|`main.c`|appelle l'une ou l'autre sans voir la différence|
|`exercice.c`, `exercice.s`|à moi de coder|

## 1. Où habitent les variables ?

**Prédire** : dans `Entity *player = malloc(sizeof(*player));`, combien y a-t-il de choses en mémoire, une ou deux ?

**Lancer** : `make adresses`

```
PILE    &player  = 0x7fff9d7b1030   (la variable pointeur)
TAS      player  = 0x5635c825f2a0   (l'entite designee)
```

**Comprendre** : il y en a deux. Les adresses changent à chaque lancement, mais elles restent très éloignées l'une de l'autre.

```
   PILE                               TAS
 +------------------+               +---------------------------+
 | player : 0x56... | ------------> | x | y | ... | next        |
 +------------------+               +---------------------------+
   disparaît à la fin                 reste jusqu'à free()
   de la fonction
```

+ `player` : la valeur du pointeur, donc l'adresse de l'entité.
+ `&player` : l'adresse du pointeur lui-même.
+ `*player` : l'entité.

## 2. La flèche est une addition

```
  x      : decalage  0
  health : decalage 24
  next   : decalage 40
```

**Prédire** : pourquoi 24 pour `health` ?

**Comprendre** : six `int` de 4 octets le précèdent (`x, y, w, h, dx, dy`), et 6 × 4 = 24. Donc :

> `e->health` veut dire : « va à l'adresse `e`, avance de 24 octets, lis un `int` ».

Les noms `health` et `next` n'existent plus dans le programme compilé : il ne reste que 24 et 40.

## 3. La même boucle en MIPS

Un processeur MIPS ne calcule que dans ses **registres**, 32 cases de 32 bits. Pour toucher la mémoire, il n'a que des instructions de lecture (`lw`, *load word*) et d'écriture (`sw`, *store word*).

|registre|usage|
|-|-|
|`$a0` à `$a3`|les arguments|
|`$v0`|la valeur de retour|
|`$t0` à `$t9`|le brouillon|
|`$sp`|le sommet de la pile|
|`$ra`|l'adresse où revenir|

|C|MIPS|
|-|-|
|`int n = 0;`|`li $v0, 0`|
|`while(list != NULL)`|`beq $a0, $zero, fin`|
|`n++;`|`addiu $v0, $v0, 1`|
|**`list = list->next;`**|**`lw $a0, 40($a0)`**|
|retour au `while`|`b boucle`|
|`return n;`|`jr $ra`|

Voilà la réponse : `e = e->next` est **une seule instruction**, « lis le mot situé à `$a0 + 40`, et range-le dans `$a0` ».

**Lancer** : `make c`, puis `make mips`. Le même `main.c` donne le même résultat avec les deux versions.

Et si `list` vaut `NULL` ? L'instruction lit l'adresse 0 + 40, qui est interdite : c'est l'erreur de segmentation (*segmentation fault*).

## 4. Lire le langage machine

**Lancer** : `make machine`

```
  10:	8c840028 	lw	a0,40(a0)
```

`8c840028` est ce que le processeur lit réellement. En binaire, découpé selon le format I du MIPS :

```
  100011   00100   00100   0000000000101000
  lw       $a0     $a0     40
  6 bits   5 bits  5 bits  16 bits
           adresse résultat décalage
```

`$a0` est le registre numéro 4, soit `00100`. Le `next` de mon jeu est là, dans les 16 derniers bits.

Deux curiosités dans cet affichage :

+ `nop` (ne rien faire) après chaque saut : le MIPS exécute toujours l'instruction qui **suit** un saut. C'est le *delay slot*. L'assembleur y place un `nop` pour nous.
+ `jal 0 <compter>` : l'adresse 0 est provisoire. Un fichier `.o` ne connaît pas encore les adresses finales ; l'**édition des liens** les remplit.

## 5. La pile sert à revenir

`compterRec()` s'appelle elle-même. Or `jal` range l'adresse de retour dans `$ra`, et il n'y a qu'un seul `$ra` : le deuxième appel écraserait le premier. On le sauve donc sur la pile.

```asm
	addiu	$sp, $sp, -24		# poser un cadre
	sw	$ra, 20($sp)		# sauver $ra
	...
	lw	$ra, 20($sp)		# reprendre $ra
	addiu	$sp, $sp, 24		# retirer le cadre
```

`make adresses` montre ces cadres côté PC :

```
  descendre(3) : &locale = 0x7fff9d7b1014
  descendre(2) : &locale = 0x7fff9d7b0fe4
  descendre(1) : &locale = 0x7fff9d7b0fb4
```

**Prédire** : combien d'octets entre deux appels ? (Réponse : 0x30, soit 48. La pile descend.)

Trois conséquences en C :

+ Une variable locale n'existe plus après `return` : son cadre est retiré. Il ne faut donc jamais retourner son adresse.
+ C'est pour cela que `initEntity()` utilise `malloc` : l'entité doit survivre à la fonction.
+ Une récursion sans fin remplit la pile : c'est le *stack overflow*.

`compter()`, elle, n'appelle personne : elle n'utilise pas du tout la pile.

## 6. Trois processeurs, un seul C

**Lancer** : `make trois`, et chercher la ligne de `list = list->next`.

|machine|processeur|instruction|`next` est à|
|-|-|-|-|
|mon PC|x86-64|`mov rdi, QWORD PTR 40[rdi]`|40|
|Linux du Yún (AR9331)|MIPS 32 bits|`lw $4,40($4)`|40|
|Arduino Yún (ATmega32U4) ou Mega|AVR 8 bits|`ldd ...,Z+20` et `ldd ...,Z+21`|**20**|

**Prédire** : pourquoi 20 sur l'AVR ? Parce qu'un `int` y fait 2 octets au lieu de 4. Et comme ses registres font 8 bits, il faut deux lectures pour une adresse de 16 bits.

Les programmes Arduino (`.ino`) deviennent donc de l'AVR, pas du MIPS. Mais le Yún porte **deux** processeurs, et celui qui fait tourner Linux est un MIPS.

> gcc écrit les registres MIPS par leur numéro : `$4` est `$a0`, `$2` est `$v0`, `$31` est `$ra`.
> Il place aussi une instruction utile dans le *delay slot* (`addiu $2,$2,1` après `bne`) : sa boucle est plus courte que la mienne.

## 7. Le pont avec mon cours FCO

**Lancer** : `make spim` (une seule fois avant : `sudo apt install spim`, ou `qtspim` pour voir les registres et la pile dans une fenêtre). Il doit afficher deux fois `3`.

**À faire dans QtSpim** : avancer avec F10 dans `compterRec` et regarder `$sp` descendre de 4 à chaque appel, puis remonter.

|partie de la leçon|chapitre 2, diapositives|
|-|-|
|2. décalages et `lw`|10 à 14|
|3. boucle|48|
|4. format I, langage machine|29 à 35|
|4. édition des liens|104 à 108|
|5. `jal`, `$ra`, pile|56 à 66|
|registres|62 et 143|
|pour la suite : tableaux et pointeurs|123 à 126|

Le même MIPS, mais deux outils et quelques différences :

|sujet|SPIM (mon cours)|gcc et qemu (cette leçon)|
|-|-|-|
|après un saut|rien de spécial|l'instruction suivante s'exécute (*delay slot*) ; l'assembleur ajoute un `nop`|
|cadre de pile|juste la place utile : 4 octets|multiple de 8, avec 16 octets réservés : 24|
|`main`|je l'écris en MIPS|il est écrit en C|
|affichage|`syscall`|`printf`|

`subi` n'existe pas dans le SPIM que j'ai essayé (version 8.0) : écrire `addi $sp, $sp, -4`. C'est d'ailleurs ce que fait le processeur, qui n'a pas de soustraction immédiate.

Autre surprise : ce même SPIM **se bloque sur un accent**, même dans un commentaire. `spim_compter.s` n'en contient donc aucun.

## À moi de coder

**Exercice 1, en C.** Dans `exercice.c`, écrire `compterVivants()` : le nombre d'entités avec `health > 0`. Vérifier avec `make exo-c`.

**Exercice 2, en MIPS.** La même fonction dans `exercice.s`. Vérifier avec `make exo-mips`.

**Exercice 3, sans ordinateur.** Encoder `lw $t0, 24($a0)` en binaire, puis en hexadécimal (`$t0` est le registre 8). Comparer ensuite avec :

```bash
mips-linux-gnu-objdump -d build/exo_mips | grep -A 12 '<compterVivants>:'
```

**Pour aller plus loin.** Dans `Entity`, déplacer `next` en première position et relancer `make adresses`. Pourquoi `make mips` compte-t-il mal, alors que `make c` compte toujours bien ? Remettre ensuite `next` à sa place.

## À retenir

+ [ ] Un pointeur est une variable comme une autre ; sa valeur est une adresse.
+ [ ] `p->champ` = adresse de `p` + un décalage fixé à la compilation.
+ [ ] La pile garde ce qui doit survivre à un appel ; `malloc` garde ce qui doit survivre à la fonction.
+ [ ] `jal` écrit `$ra` ; une fonction qui en appelle une autre doit le sauver.
+ [ ] Le même C donne des instructions et des tailles différentes selon le processeur.

---

*Leçon écrite avec Claude Code le 2026-12-25. Vérifiée sous Ubuntu 24.04 avec gcc 13.3 et qemu.*
