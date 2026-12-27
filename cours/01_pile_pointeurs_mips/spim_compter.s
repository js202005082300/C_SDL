# Fichier spim_compter.s : la lecon 1 pour SPIM et QtSpim, le simulateur de mon cours FCO.
# Pas d'accents dans ce fichier : SPIM 8.0 se bloque en les lisant.
# Tout est dans un seul fichier : la liste, main, compter et compterRec.
#
#   Terminal : make spim
#   QtSpim   : File > Reinitialize and Load File, puis F10 pour avancer d'une instruction

	.data
# Trois entites. Une Entity = 10 int (40 octets), puis next (4 octets).
#	x  y  w   h   dx  dy health score side texID  next
e1:	.word	10, 10, 50, 50, 0,  0, 100, 0, 0, 0,  e2
e2:	.word	90, 20, 50, 50, -2, 0, 0,   0, 1, 2,  e3
e3:	.word	90, 40, 50, 50, -3, 0, 100, 0, 1, 2,  0

	.text
	.globl	main
main:
	la	$a0, e1			# $a0 = &e1, la tete de la liste
	jal	compter
	move	$a0, $v0		# afficher le resultat
	jal	afficher

	la	$a0, e1
	jal	compterRec
	move	$a0, $v0
	jal	afficher

	li	$v0, 10			# syscall 10 : fin du programme
	syscall

# ---------------------------------------------------------------------
# int compter(Entity *list)
# ---------------------------------------------------------------------
compter:
	add	$v0, $zero, $zero	# n = 0
boucle:
	beq	$a0, $zero, fin		# if(list == NULL) on sort
	addi	$v0, $v0, 1		# n++
	lw	$a0, 40($a0)		# list = list->next
	j	boucle
fin:
	jr	$ra

# ---------------------------------------------------------------------
# int compterRec(Entity *list)
# ---------------------------------------------------------------------
compterRec:
	bne	$a0, $zero, suite	# if(list == NULL)
	add	$v0, $zero, $zero	#     return 0
	jr	$ra
suite:
	addi	$sp, $sp, -4		# PUSH $ra
	sw	$ra, 0($sp)

	lw	$a0, 40($a0)		# argument : list->next
	jal	compterRec

	addi	$v0, $v0, 1		# 1 + le resultat
	lw	$ra, 0($sp)		# POP $ra
	addi	$sp, $sp, 4
	jr	$ra

# ---------------------------------------------------------------------
# void afficher(int n)           Affiche n et passe a la ligne
# ---------------------------------------------------------------------
afficher:
	li	$v0, 1			# syscall 1 : afficher l'entier $a0
	syscall
	li	$v0, 11			# syscall 11 : afficher le caractere $a0
	li	$a0, 10			# 10 = '\n'
	syscall
	jr	$ra
