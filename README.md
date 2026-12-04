# tp_note_opengl
## Instructions 
Le programme est compilé avec cmake.

Il faut changer la variable path dans le fichier main.ccp avec l'emplacement du fichier main.cpp pour que le programme lise les fichiers au bon endroit.

Parfois il faut lancer le programme plusieurs fois avant que quelque chose s'affiche je ne sais pas pourquoi.

## Fonctionnalités

### Marchent

Virage à droite et à gauche avec q et d (mais il y a un à-coup que je n'ai pas réussi à retirer)

La lumière ponctuelle tourne autour du plan (mais éclaire à travers)

L'avion avance tout seul

La vitesse peut être ajustée avec z et s entre deux limites

La puissance de la lumière ponctuelle est ajustable dans un slider

### Non fonctionnel

Les rotations vers le haut et le bas avec espace et shift sont implémentées mais il y a un problème sur la gestion des angles de rotation j'ai essayé de changer l'emplacement du centre du modèle dans blender mais cela n'a rien résolu