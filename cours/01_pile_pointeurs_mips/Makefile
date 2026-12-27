# Leçon 1 : pile, pointeurs et MIPS
#
#   Une règle se lit :   cible : ce dont elle a besoin
#   	(tabulation)     la commande qui la fabrique
#   $@ = la cible    $< = le premier besoin    $^ = tous les besoins

CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic-errors -g

# Compilateur croisé : il tourne sur le PC, mais produit du code MIPS.
MIPS_CC = mips-linux-gnu-gcc
MIPS_RUN = qemu-mips
AVR_CC = avr-gcc

all: adresses

adresses: build/adresses
	./build/adresses

# La même fonction main, avec les fonctions en C puis en MIPS
c: build/main_c
	./build/main_c

mips: build/main_mips
	$(MIPS_RUN) ./build/main_mips

# Le simulateur de mon cours FCO
spim:
	spim -file spim_compter.s

# Le langage machine : à gauche les nombres, à droite leur traduction
machine: build/compter_mips.o
	mips-linux-gnu-objdump -d $<

# compter.c traduit par gcc pour trois processeurs
trois: build/compter_x86.s build/compter_mips.s build/compter_avr.s
	@for f in $^; do echo "===== $$f"; sed -n '/^compter:/,/\.size/p' $$f | grep -E '^[.$$]?[A-Za-z]+[0-9]*:|^[[:space:]]+[a-z]'; done

exo-c: build/exo_c
	./build/exo_c

exo-mips: build/exo_mips
	$(MIPS_RUN) ./build/exo_mips

# --- Fabrication ------------------------------------------------------

build:
	mkdir -p build

build/adresses: adresses.c entite.h | build
	$(CC) $(CFLAGS) -o $@ $<

build/main_c: main.c compter.c entite.h | build
	$(CC) $(CFLAGS) -o $@ main.c compter.c

build/main_mips: main.c compter.s entite.h | build
	$(MIPS_CC) $(CFLAGS) -static -o $@ main.c compter.s

build/compter_mips.o: compter.s | build
	$(MIPS_CC) -c -o $@ $<

build/compter_x86.s: compter.c entite.h | build
	$(CC) -O1 -S -masm=intel -fcf-protection=none -fno-asynchronous-unwind-tables -o $@ $<

build/compter_mips.s: compter.c entite.h | build
	$(MIPS_CC) -O1 -S -mno-abicalls -fno-pic -fno-asynchronous-unwind-tables -o $@ $<

build/compter_avr.s: compter.c entite.h | build
	$(AVR_CC) -mmcu=atmega32u4 -O1 -S -o $@ $<

build/exo_c: test_exercice.c exercice.c entite.h | build
	$(CC) $(CFLAGS) -o $@ test_exercice.c exercice.c

build/exo_mips: test_exercice.c exercice.s entite.h | build
	$(MIPS_CC) $(CFLAGS) -static -o $@ test_exercice.c exercice.s

clean:
	rm -rf build

.PHONY: all adresses c mips spim machine trois exo-c exo-mips clean
