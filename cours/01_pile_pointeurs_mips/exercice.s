# Fichier exercice.s : le même exercice, en MIPS. À faire après la version C.
# Vérifier : make exo-mips
#
# Pars de la fonction compter de compter.s. Il te manque deux choses :
#   1. lire health dans un registre de travail ($t0) : à quel décalage est-il ?
#   2. sauter par-dessus « n++ » si health <= 0 : cherche l'instruction blez

	.set	reorder
	.text
	.globl	compterVivants
compterVivants:
	li	$v0, -1
	jr	$ra
