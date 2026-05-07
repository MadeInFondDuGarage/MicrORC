/*
List des OK
Menu principal-> ok pas de bug et tout s'affiche correctement
Les sous menu sont OK
Menu Model -> EX, MIX,VX,Chrono est OK
Améliorer le Vbat -> Ok avec le nouveau menu
Améliorer le contrast -> Ok avec le nouveau menu
Revoir menu attribution Ex -> Ok avec le nouveau menu
Améliorer le menu Timer radio -> OK
Revoir le menu etallonnage EX -> apres reflexion on ne touche a rien
Revoir le menu select pour les model a ouvrir->Marche parfaitement, aucune raison de le modifier en particulier
Revoir le menu réglages des nom -> OK meme base mais plus pratique.
Revoir la page d'acceuil -> Ok plutot pas mal. mais on peut toujours faire mieux..
sauvegarde des trims a faire et augmenter la sauvegarde des heures -> ok fait et marche 
supprimer le timer de la radio-> Ok supprimer utilisation du timer model.
dans le menu chrono ajouter le raz du temps model et permettre de choisir si > ou < au seuil. -> Ok fait la sauvegarde aussi.
faire un menu spécial gaz, pour rajouter le tc et le pt du trims->OK
supprimer les expo des aux? ->OK

List des TODO

modifier les valeur pour le tc.
reflechir sur les reverse des VX et la place récupérer ?quoi en faire?
augmenter la vitesse de passage des ecran d'acceuil.
remettre les trims a 0 apres un passage sur le calibrage.


créer un export des modèles via le sérial
*/

/*
Debug
rechercher le soucis pour la sauvegarde du temps model.

*/

/*
Informations de vitesse de calcul du background
Protocole view out dsm2 -> 1936us
Alarmes_int entre 16 et 320us en fonction des déclenchements du tone ou pas
EX 3400us
MX 472us
VX 720us
EX-MX-VX-Alarme+Chrono->3200us exclus l'analogique
EX-MX-VX-Alarme+Chrono->5048us inclus l'analogique

full 5568us Parfait en fin de trame PPm pour la synchro
*/

