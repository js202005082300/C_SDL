# Mode opératoire : tirer les jeux, pousser les cours (Linux)

```
   GitHub  ---- git clone (1re fois), git pull (ensuite) ---->  mon PC
   GitHub  <--- git add, git commit, git push ----------------  mon PC
```

> Complète ma note [Aide/Git.md](https://github.com/js202005082300/Aide-memoires/blob/main/Aide/Git.md).
> Commandes pour Ubuntu, Debian ou Mint. Ailleurs, seule la ligne `apt` change.

## 1. Préparer le PC (une seule fois)

```bash
sudo apt update
sudo apt install git gh

git config --global user.name "js202005082300"
git config --global user.email "65045914+js202005082300@users.noreply.github.com"
git config --global init.defaultBranch main
git config --global pull.rebase false

gh auth login
```

+ L'adresse `noreply` est celle que GitHub fournit : mes commits me sont attribués sans publier mon e-mail.
+ `gh auth login` : choisir **GitHub.com**, **HTTPS**, **Yes**, puis **Login with a web browser**. Git n'a plus besoin de mot de passe ensuite.
+ Vérifier : `gh auth status`

## 2. Tirer les jeux

La première fois :

```bash
sudo apt install build-essential gdb valgrind libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev

mkdir -p ~/Projets && cd ~/Projets
git clone https://github.com/js202005082300/C_SDL.git
cd C_SDL

make -B && ./prog                                   # mon jeu de 2022
make -f Makefile.plus && ./prog_plus                # le jeu enrichi
```

`-B` oblige `make` à tout recompiler : le dépôt contient déjà un `prog`, compilé sur une autre machine.

Les fois suivantes :

```bash
cd ~/Projets/C_SDL
git restore prog player.save     # voir l'encadré
git pull
```

> **Piège.** `prog` et `player.save` sont enregistrés dans Git. Compiler ou jouer les « modifie », et cela peut bloquer `git pull`. `git restore` remet la version du dépôt : à utiliser sur ces deux fichiers, **jamais sur du code que je veux garder**.

## 3. Travailler sur une leçon

```bash
sudo apt install gcc-mips-linux-gnu qemu-user spim gcc-avr avr-libc     # une seule fois

cd ~/Projets/C_SDL
git restore prog player.save
git switch cours/01-pile-pointeurs-mips
git pull

cd cours/01_pile_pointeurs_mips
make adresses
```

Envoyer mon exercice, même s'il est faux :

```bash
git status                       # 1. regarder
git diff                         # 2. relire
git add exercice.c               # 3. choisir
git commit -m "Leçon 1 : mon exercice en C"
git push                         # 4. envoyer
```

## 4. Pousser mes cours UNamur

Les documents des professeurs vont dans un dépôt **privé** : `C_SDL` et `Aide-memoires` sont publics.

La première fois :

```bash
mkdir -p ~/Projets/Cours-UNamur/MIPS/{theorie,exercices,code}
cd ~/Projets/Cours-UNamur
echo "# Cours UNamur" > README.md
```

Copier les fichiers dans ces dossiers, par exemple :

```
Cours-UNamur/
├── README.md
└── MIPS/
    ├── theorie/      les PDF et les diapositives
    ├── exercices/    les énoncés et les corrigés
    └── code/         les fichiers .asm ou .s
```

Puis :

```bash
find . -type f -size +100M       # ne doit rien afficher : GitHub refuse ces fichiers

git init -b main
git add .
git status                       # vérifier la liste avant d'envoyer
git commit -m "Ajout du cours de MIPS"
gh repo create Cours-UNamur --private --source=. --push
```

Vérifier qu'il est bien privé (doit afficher `PRIVATE`) :

```bash
gh repo view Cours-UNamur --json visibility --jq .visibility
```

Les fois suivantes :

```bash
cd ~/Projets/Cours-UNamur
git pull
git add .
git status
git commit -m "Ajout des exercices de MIPS"
git push
```

## 5. En cas de problème

|message|cause|solution|
|-|-|-|
|`Your local changes ... would be overwritten`|un fichier modifié gêne `pull` ou `switch`|si c'est `prog` ou `player.save` : `git restore`. Si c'est mon code : `git add` et `git commit` d'abord|
|`rejected ... fetch first`|GitHub a des commits que je n'ai pas|`git pull`, puis `git push`|
|`CONFLICT`|la même ligne a changé des deux côtés|ouvrir le fichier, garder la bonne version, retirer `<<<<<<<`, `=======` et `>>>>>>>`, puis `git add` et `git commit`|
|`Authentication failed`|connexion absente ou expirée|`gh auth login`, puis `gh auth setup-git`|
|`Couldn't open src/gfx/...`|le jeu est lancé depuis un autre dossier|`cd ~/Projets/C_SDL`, puis `./prog`|
|`SDL.h: No such file or directory`|SDL2 absente|la ligne `apt install` de la partie 2|

Deux habitudes : `git status` avant chaque commande importante, et jamais `git push --force`.
