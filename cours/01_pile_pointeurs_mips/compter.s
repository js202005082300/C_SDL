# Fichier compter.s : les deux fonctions de compter.c, écrites à la main en MIPS.
#
#   $a0 : premier argument      $v0 : valeur de retour
#   $sp : sommet de la pile     $ra : adresse où revenir après la fonction
#   $t0 : registre de travail   $zero : vaut toujours 0
#
# .set reorder : l'assembleur s'occupe lui-même de l'instruction qui suit chaque
# saut (le « delay slot »). Voir la leçon, partie 4.
# .option pic0 : jal reste un saut direct, comme dans un cours de MIPS.

	.set	reorder
	.option	pic0
	.text

# ---------------------------------------------------------------------
# int compter(Entity *list)      Une boucle : la pile ne sert pas.
# ---------------------------------------------------------------------
	.globl	compter
compter:
	li	$v0, 0			# n = 0
boucle:
	beq	$a0, $zero, fin		# if(list == NULL) on sort
	addiu	$v0, $v0, 1		# n++
	lw	$a0, 40($a0)		# list = list->next    (next est à l'octet 40)
	b	boucle
fin:
	jr	$ra			# return n

# ---------------------------------------------------------------------
# int compterRec(Entity *list)   Un appel : il faut sauver $ra sur la pile.
#
#   cadre de 24 octets :   20($sp) : $ra sauvé
#                          16($sp) : vide (le cadre reste un multiple de 8)
#                           0($sp) : 16 octets réservés pour la fonction appelée
# ---------------------------------------------------------------------
	.globl	compterRec
compterRec:
	bne	$a0, $zero, suite	# if(list == NULL)
	li	$v0, 0			#     return 0
	jr	$ra
suite:
	addiu	$sp, $sp, -24		# poser un cadre : la pile descend
	sw	$ra, 20($sp)		# sauver $ra, car jal va l'écraser

	lw	$a0, 40($a0)		# argument : list->next
	jal	compterRec		# $ra = ici ; saut

	addiu	$v0, $v0, 1		# 1 + le résultat
	lw	$ra, 20($sp)		# reprendre $ra
	addiu	$sp, $sp, 24		# retirer le cadre
	jr	$ra
