

# Bataille Navale en C
Ce projet est une version du jeu classique Bataille Navale, développée en langage C dans le cadre du 2ème semestre du B.U.T. Génie Électrique et Informatique Industrielle (GEII).

# Prérequis
Ce jeu est conçu pour fonctionner principalement sous Linux ou macOS. Sous Windows, il faut adapter le code (voir remarques ci-dessous).

# Compilation
Sous Linux/Mac :
```sh
gcc bataille_navale.c -o bataille_navale
```
Sous Windows :
Le code utilise des bibliothèques Unix (`termios`, `unistd`, `arpa/inet`). Pour Windows, il faut remplacer ces parties par `<conio.h>` et `<winsock2.h>`.

# Fonctionnement
- Mode solo contre l’ordinateur avec plusieurs niveaux de difficulté.
- Mode multi-joueur local (deux joueurs sur le même ordinateur).
- Mode réseau pour jouer contre un autre joueur via le réseau local.

# Contrôles
- Flèches du clavier pour naviguer.
- `Entrée` pour valider.
- `r` pour changer la rotation d’un bateau.
- `x` pour recommencer ou quitter.

# Remarques
- Les couleurs et le contrôle du terminal sont optimisés pour les systèmes Unix.
- Pour jouer en réseau, le port 8080 doit être ouvert sur votre machine.

# Plus d’informations
Le jeu affiche le plateau, permet de placer les bateaux, et propose différents modes de jeu. Les parties gagnées et perdues sont comptabilisées.
