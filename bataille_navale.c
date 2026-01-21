#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>
#include <arpa/inet.h>

int getch(void) {//récupération de caracteres sans clique entrée
  int ch;
  struct termios oldt;
  struct termios newt;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt); 
  ch = getchar();
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  return ch; 
}
#define nombre_niveau 3
char *listeNiveau[nombre_niveau] = { "Facile", "Moyen", "Difficile" };

#define nombre_bateau 5
int bateaux_taille[nombre_bateau] = {5,4,3,3,2};

#define tableau_largeur 10
#define tableau_longueur 10

#define VIDE 0
#define BATEAU 1
#define RATER 2
#define TOUCHER 3


#define ROUGE "\e[38;2;255;65;65m"
#define VERT "\e[38;2;92;255;87m"
#define ORANGE "\e[38;2;255;122;49m"
#define VISEUR "\e[41m"
#define RESET "\033[0m"
#define CURSEUR_CACHE "\033[?25l"
#define CURSEUR_ACTIF "\033[?25h"

typedef struct {
    int taille;
    int i;
    int j;
    int rotation;  
} bateau; 

#define VERTICAL 0
#define HORIZONTAL 1

#define REPONSE_RATER 0
#define REPONSE_TOUCHER 1
#define REPONSE_REESSAIE 2

#define CLAVIER_ENTRER 0
#define CLAVIER_HAUT 1
#define CLAVIER_BAS 2
#define CLAVIER_DROIT 3 
#define CLAVIER_GAUCHE 4
#define CLAVIER_X 5
#define CLAVIER_R 6
int recuperer_saisie_clavier();
int choix_elements();
void vider_tableau(int tableau[tableau_largeur][tableau_longueur]);
void deplacement2D();
void affichage_couleur(char *chaine, char *couleur);
int toucher_tableau(int grille[tableau_largeur][tableau_longueur],int saisi_i, int saisi_j);
void afficher_tableau(int grille[tableau_largeur][tableau_longueur], int affichage_joueur ,int dessus_i, int dessus_j);
int ajouter_bateau(int grille[tableau_largeur][tableau_longueur], bateau Bateau);
int nrand(int a, int b);//génére un nombre aléatoire entre a et b
void jeu_solo();
void jeu_multi();
void jeu_reseau_creation();
void jeu_reseau_connection();

int main(){
	printf(CURSEUR_CACHE);
	srand(time(NULL));
	int continuer = 1;
	#define nombre_de_choix 4
	int type_jeu;
	char *jeux[nombre_de_choix] = {"contre-ordinateur", "multi-joueur", "réseau", "quitter"};
	while(continuer) {
		system("clear");//efface toutes les lignes
		printf("Choissisez un type de mode\n");
		type_jeu = choix_elements(jeux, nombre_de_choix);
		system("clear");//efface toutes les lignes
		switch(type_jeu){
			case 0:
				{
					jeu_solo();
				}
				break;
			case 1:
				{
					jeu_multi();
				}
				break;
			case 2:
				{
					char *choix_reseau[2] = {"crée", "connection"};
					type_jeu = choix_elements(choix_reseau, 2);
					printf("\n");
					if(type_jeu == 0){
						jeu_reseau_creation();
					} else {
						jeu_reseau_connection();
					}
				}
				break;
			case 3:
				{
					continuer = 0;
				}
				break;
		}
		
	}
	return EXIT_SUCCESS;
}

int recuperer_saisie_clavier(){
	while(1){
		int c = getch();
		switch(c){
			case '\033':
				getch(); //[		
				switch(getch()) { //recuperation
					case 'A'://haut
					   	return CLAVIER_HAUT;
					case 'B'://bas
						return CLAVIER_BAS;
					case 'C'://droit
					   	return CLAVIER_DROIT;
					case 'D'://gauche
						return CLAVIER_GAUCHE;
				}
			break;
			case '\n':
				return CLAVIER_ENTRER;
			case 'x':
			case 'X':
				return CLAVIER_X;
			case 'r':
			case 'R':
				return CLAVIER_R;
		}
	}
}

int choix_elements(char *elements[], int nombre_elements){
	int i;
	int dernierReponse;
	int saisi = 0;
	do {
		printf("\r");
		for(i = 0;i<nombre_elements;i++){
			if (i == saisi)
				printf("%s", VISEUR);
			printf("%s",elements[i]);
			if (i == saisi)
				printf("%s", RESET);
			printf(" ");
		}
		dernierReponse = recuperer_saisie_clavier();
 		switch(dernierReponse) { //recuperation
			case CLAVIER_GAUCHE://haut
				saisi--;
				if(saisi < 0)
					saisi = nombre_elements - 1;
				break;
			case CLAVIER_DROIT:
				saisi++;
				if(saisi == nombre_elements)
					saisi = 0;
				break;
		}
 	} while (dernierReponse != CLAVIER_ENTRER);
 	return saisi;
}	

void utilisateur_placement_bateau(int tableau[tableau_largeur][tableau_longueur], bateau bateaux[nombre_bateau]){
	int sur_bateau = 0;
	int rotation = 0;
	int continuer = 1;
	int sans_erreur = 1;
	
	
	int saisi_i= 0;
	int saisi_j = 0;
	
	while(continuer) {//boucle jeu
		system("clear");//efface toutes les lignes
		if(!sans_erreur){
			affichage_couleur("Erreur sur le placement.",ROUGE);
		}
		printf("\n");
		afficher_tableau(tableau, 1, saisi_i, saisi_j);
		
		printf("\n");
		if(sur_bateau == nombre_bateau){
			affichage_couleur("Cliquer entrée pour terminer.", VERT);
		} else {
			printf("Cliquer entrée pour placer un bateau.");
		}
		printf("\nCliquer r pour changer la rotation du bateau.\nCliquer x pour recommencer.");
		
		printf("\n\nOrientation courrament: ");
		
		if(rotation == VERTICAL){
			printf("vertical");	
		}else {
			printf("horizontal");
		}
		printf("\n");
		
		switch(recuperer_saisie_clavier()){
			case CLAVIER_HAUT:
				saisi_j--;	
				if(saisi_j<0)saisi_j=0;
			break;
			case CLAVIER_BAS:
				saisi_j++;
				if(saisi_j>=tableau_longueur) saisi_j = tableau_longueur-1;	
			break;
			case CLAVIER_GAUCHE:
				saisi_i--;
				if(saisi_i < 0)saisi_i=0;
			break;
			case CLAVIER_DROIT:
				saisi_i++;		
				if(saisi_i>=tableau_largeur) saisi_i = tableau_largeur-1;
			break;
			case CLAVIER_ENTRER:
				if(sur_bateau == nombre_bateau){
					continuer = 0;
					break;
				}	
				bateaux[sur_bateau].rotation = rotation;
				bateaux[sur_bateau].i = saisi_i;
				bateaux[sur_bateau].j = saisi_j;
				sans_erreur = ajouter_bateau(tableau, bateaux[sur_bateau]);
				if(sans_erreur){
					sur_bateau++;
				}
			break;
			case CLAVIER_R:
				if(rotation == VERTICAL){
					rotation = HORIZONTAL;
				} else {
					rotation = VERTICAL;
				}
			break;
			case CLAVIER_X:
				sur_bateau = 0;
				vider_tableau(tableau);
			break;
		}
	}
}	
void vider_tableau(int tableau[tableau_largeur][tableau_longueur]){
	for(int i = 0;i<tableau_largeur;i++){
		for(int j = 0;j<tableau_longueur;j++){
			tableau[i][j] = VIDE;
		}		
	}
}
void affichage_couleur(char *chaine, char *couleur){
	printf("%s%s%s", couleur,chaine, RESET);
}
int toucher_tableau(int grille[tableau_largeur][tableau_longueur], int saisi_i, int saisi_j){
	switch(grille[saisi_i][saisi_j]){
		case VIDE:
			grille[saisi_i][saisi_j] = RATER;
			return REPONSE_RATER;
		case BATEAU:
			grille[saisi_i][saisi_j] = TOUCHER;
			return REPONSE_TOUCHER;
		default:
			return REPONSE_REESSAIE;
	}
}

int ajouter_bateau(int grille[tableau_largeur][tableau_longueur], bateau Bateau){
	int k,Case;
	
	for(k = 0; k < Bateau.taille;k++){
		if(Bateau.rotation == VERTICAL){
			Case = grille[Bateau.i][Bateau.j+k];	
			if(tableau_longueur <= Bateau.j + k){
				return 0;
			}			
		} else {
			Case = grille[Bateau.i+k][Bateau.j]; 
			if(tableau_largeur <= Bateau.i + k){
				return 0;
			}				
		}
		if(Case == BATEAU){
			return 0;
		}
	}
	
	for(k = 0; k < Bateau.taille;k++){
		if(Bateau.rotation == VERTICAL){
			grille[Bateau.i][Bateau.j+k] = BATEAU;		
		} else {
			grille[Bateau.i+k][Bateau.j] = BATEAU; 					
		}
	}
	return 1;
}

void afficher_tableau(int grille[tableau_largeur][tableau_longueur], int affichage_joueur,int dessus_i,int dessus_j){
	int i,j,a;
	/*
	Affichage du haut du tableau
	*/
	printf("█");
	for(i = 0;i<tableau_largeur;i++){
		printf("██");	
	}

	printf("██\n");
	/*
	Affichage des grilles
	*/
	for(j = 0;j<tableau_longueur;j++){
		printf("█ ");	
		for(i = 0;i<tableau_largeur;i++){
			a = grille[i][j];
			if(a == BATEAU && !affichage_joueur){//si l'élément a afficher est une partie d'un bateau et l'affichage est de l'ennemi, on ne l'affiche pas.
				a = VIDE;
			}
			if(i == dessus_i && j == dessus_j){
				printf("%s",VISEUR);
			}
			switch(a){
				case VIDE:
					printf("·");
				break;
				case BATEAU:
					printf("#");
				break;
				case RATER:
					affichage_couleur("x", ROUGE);
				break;
				case TOUCHER:
					affichage_couleur("x", VERT);
				break;
				default:
					affichage_couleur("?", ROUGE);
				break;
			};	
			if(i == dessus_i && j == dessus_j){
				printf("%s", RESET);
			}
			printf(" ");
		}		
		printf("█\n");
	}
	/*
	Affichage du bas du tableau
	*/
	printf("█");
	for(i = 0;i<tableau_largeur;i++){
		printf("██");	
	}
	printf("██\n");
}

int nrand(int a, int b){
	return rand() % (b + 1 - a) + a;
}

void jeu_solo(){
	
	printf("Choissisez un niveau de difficulté!\n");	
	int saisi_niveau = choix_elements(listeNiveau, nombre_niveau);
	int i, saisi_i, saisi_j, dernierReponse, tir_restant, case_restant;
	int gagne = 0;
	int perdu = 0;
	bateau bateaux[nombre_bateau];
	int grille_bateaux[tableau_largeur][tableau_longueur] = { VIDE };
	while(1){
		vider_tableau(grille_bateaux);
		dernierReponse = -1;
		tir_restant = 20 + (15 * (nombre_niveau - saisi_niveau));//SAISI_I EST LE NIVEAU DE DIFFICULTÉE SAISI, DONC 15 TIR DE MOINS POUR CHAQUE NIVEAU DE DIFFICULTÉ.
		case_restant = 0;
		saisi_i = saisi_j = 0;
		
		for(i = 0; i< nombre_bateau; i++){	
			bateaux[i].taille = bateaux_taille[i];
			bateaux[i].rotation = nrand(0,1);
			do{
				bateaux[i].i = nrand(0,tableau_largeur - 1);
				bateaux[i].j = nrand(0,tableau_longueur - 1);
			} while (!ajouter_bateau(grille_bateaux, bateaux[i]));
			
			case_restant += bateaux[i].taille;
		}
		
		while (1){//boucle jeu
			system("clear");//efface toutes les lignes
			printf("TIR RESTANT : %d\nCASE BATEAUX RESTANT : %d\n", tir_restant, case_restant);
			switch(dernierReponse){
				case REPONSE_RATER:
					affichage_couleur("Ratée..",ROUGE);
					break;
				case REPONSE_TOUCHER:
					affichage_couleur("Touché!",VERT);
					break;
				case REPONSE_REESSAIE:
					affichage_couleur("Cette case a déja été touchée.. reessayer svp." ,ORANGE);
					break;
			};	
			
			printf("\n");
			
			afficher_tableau(grille_bateaux, 0, saisi_i, saisi_j);
			switch(recuperer_saisie_clavier()){
				case CLAVIER_HAUT:
					saisi_j--;	
					if(saisi_j<0)saisi_j=0;
				break;
				case CLAVIER_BAS:
					saisi_j++;
					if(saisi_j>=tableau_longueur) saisi_j = tableau_longueur-1;	
				break;
				case CLAVIER_GAUCHE:
					saisi_i--;
					if(saisi_i < 0)saisi_i=0;
				break;
				case CLAVIER_DROIT:
					saisi_i++;		
					if(saisi_i>=tableau_largeur) saisi_i = tableau_largeur-1;
				break;
				case CLAVIER_ENTRER:
					tir_restant--;
					dernierReponse = toucher_tableau(grille_bateaux, saisi_i, saisi_j);
					switch(dernierReponse){
						case REPONSE_RATER:
						break;
						case REPONSE_TOUCHER:
							case_restant--;
						break;
						case REPONSE_REESSAIE:
							tir_restant++;
						break;
					};	
				break;
			};
			
			system("clear");//efface toutes les lignes
			if(case_restant <= 0){//victoire
				gagne++;
				printf("%sVous avez gagné la partie avec %d tir restant!", VERT, tir_restant);
				break;//sort de la boucle 1
			}
			else if (tir_restant <= 0) {//defaite
				perdu++;
				printf("%sVous avez perdu la partie avec %d bateaux restant...", ROUGE, case_restant);
				break;//sort de la boucle 1
			}	
		}
		printf("%s\n\nMode : %s\nVous avez gagnée %d parties\nVous avez perdu %d parties\n\n",RESET,listeNiveau[saisi_niveau], gagne, perdu);
		printf("Appuyez entrée pour recommencer\nx pour retourner au menu.\n");
		switch(recuperer_saisie_clavier()){
			case CLAVIER_ENTRER:
				break;
			case CLAVIER_X:
				return;//quitte entiérement
		}
		
	}
}
void jeu_multi(){
	int i, joueur1_case_restant,joueur2_case_restant;
	
	int saisi_i= 0;
	int saisi_j = 0;
	
	int joueur1_victoire = 0;
	int joueur2_victoire = 0;
		
	while (1){
		joueur1_case_restant = 0;
		joueur2_case_restant = 0;
		
		bateau joueur1_bateaux[nombre_bateau];
		bateau joueur2_bateaux[nombre_bateau];
		for(i = 0; i < nombre_bateau; i++){	
			joueur1_bateaux[i].taille = joueur2_bateaux[i].taille = bateaux_taille[i];
			joueur1_bateaux[i].rotation = joueur2_bateaux[i].rotation = 0;
			joueur1_bateaux[i].i = joueur2_bateaux[i].j = 0;
			joueur1_bateaux[i].j = joueur2_bateaux[i].j = 0;
			
			joueur1_case_restant += bateaux_taille[i];
		}
		joueur2_case_restant = joueur1_case_restant;//meme nombre de bateau et case pour tout joueurs;

		printf("Joueur 1, appuyez entrée pour placer vos bateau");
		while(recuperer_saisie_clavier() != CLAVIER_ENTRER);//attente pour clavier entrée
		
		int joueur1_grille_bateaux[tableau_largeur][tableau_longueur] = { VIDE };
		utilisateur_placement_bateau(joueur1_grille_bateaux, joueur1_bateaux);

		system("clear");//efface toutes les lignes
		printf("Joueur 2, appuyez entrée pour placer vos bateau");
		while(recuperer_saisie_clavier() != CLAVIER_ENTRER);//attente pour clavier entrée
		
		int joueur2_grille_bateaux[tableau_largeur][tableau_longueur] = { VIDE };
		utilisateur_placement_bateau(joueur2_grille_bateaux, joueur2_bateaux);
	
		saisi_i = saisi_j = 0;
		
		int dernierReponse = -1;		
		int (*sur_tableau)[tableau_longueur] = joueur2_grille_bateaux;
		sur_tableau = joueur2_grille_bateaux;
		while (1){//boucle jeu
			system("clear");//efface toutes les lignes
			if(sur_tableau == joueur1_grille_bateaux){
				printf("TOUR JOUEUR 2");
			}else{
				printf("TOUR JOUEUR 1");
			}
			printf("\nCASE BATEAUX RESTANT : ");
			if(sur_tableau == joueur1_grille_bateaux){
				printf("%d", joueur1_case_restant);
			}else{
				printf("%d", joueur2_case_restant);
			}
			printf("\n");
			
			switch(dernierReponse){
				case REPONSE_RATER:
					affichage_couleur("Ratée..",ROUGE);
					break;
				case REPONSE_TOUCHER:
					affichage_couleur("Touché!",VERT);
					break;
				case REPONSE_REESSAIE:
					affichage_couleur("Cette case a déja été touchée.. reessayer svp." ,ORANGE);
					break;
			};	
			
			printf("\n");
			afficher_tableau(sur_tableau, 0, saisi_i, saisi_j);
			if(joueur1_case_restant == 0 || joueur2_case_restant == 0){//PARTIE TERMINÉE.
				break;
			};
			if(dernierReponse != -1 && dernierReponse == REPONSE_RATER){
				sleep(1);		
				if(sur_tableau == joueur1_grille_bateaux){
					sur_tableau = joueur2_grille_bateaux;
				} else {
					sur_tableau = joueur1_grille_bateaux;
				}
				dernierReponse = -1;
				continue;
			}
			
			switch(recuperer_saisie_clavier()){
				case CLAVIER_HAUT:
					saisi_j--;	
					if(saisi_j<0)saisi_j=0;
				break;
				case CLAVIER_BAS:
					saisi_j++;
					if(saisi_j>=tableau_longueur) saisi_j = tableau_longueur-1;	
				break;
				case CLAVIER_GAUCHE:
					saisi_i--;
					if(saisi_i < 0)saisi_i=0;
				break;
				case CLAVIER_DROIT:
					saisi_i++;		
					if(saisi_i>=tableau_largeur) saisi_i = tableau_largeur-1;
				break;
				case CLAVIER_ENTRER:
					dernierReponse = toucher_tableau(sur_tableau, saisi_i, saisi_j);
					switch(dernierReponse){
						case REPONSE_TOUCHER:
							if(sur_tableau == joueur1_grille_bateaux){
								joueur1_case_restant--;
							}else{
								joueur2_case_restant--;
							}
						break;
					};	
				break;
			}
		}	
		printf("%sFélécitations joueur ",VERT);
		if(joueur1_case_restant<=0){//victoire pour joueur 2
			joueur2_victoire++;
			printf("2! Vous avez gagné avec %d case bateau restantes!", joueur2_case_restant);
		} else { //victoire pour joueur 1
			joueur1_victoire++;
			printf("1! Vous avez gagné avec %d case bateau restantes!", joueur1_case_restant);
		}
			
		printf("%s\nJoueur 1 a gagnée %d parties\nJoueur 2 a gagnée %d parties\n\n",RESET, joueur1_victoire,joueur2_victoire);
		printf("Appuyez entrée pour recommencer\nx pour retourner au menu.\n");
	
		switch(recuperer_saisie_clavier()){
			case CLAVIER_ENTRER:
				break;
			case CLAVIER_X:
				return;//quitte entiérement
		}
		system("clear");//efface toutes les lignes		
		printf("%s\n",RESET);	
	}
}

#define JEU_PORT 8080
#define ADDRESSE_SERVEUR "127.0.0.1"
#define taille_message 1024
void jeu_reseau_creation(){
  	int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
 
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        return;
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        return;
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(JEU_PORT);

    // Forcefully attaching socket to the port 8080
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        return;
    }
    if (listen(server_fd, 1) < 0) { // Allow only one pending connection
        perror("listen");
        return;
    }

	//Notre serveur a été crée.. on attend une personne dans le réseau pour qu'elle se connecte!
	
    printf("Attente d'une personne..!\n");

    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        return;
    }

	int envoie[taille_message] = {0};
 	int recu[taille_message] = {0};
 
	
    printf("Nouvel utilisateur connécté.\n");


	while(1){//on lis 
		read(new_socket, recu, taille_message);
		printf("%d %d %d\n", recu[0], recu[1], recu[2]);
	};
}
void lire_message(int message[taille_message]){
	int i;
	int taille = message[0];
	for(i = 0; i < taille; i++){
		message[i] = message[i + 1];
	}
}
void ecriture_message(int message[taille_message], int taille){
	int i;
	int nouvel_message[taille_message] = {0};
	for(i = 0;i < taille; i++){
		nouvel_message[i] = message[i];
	}
	message[0] = taille;
	for(i = 0;i < taille; i++){
		message[i + 1] = nouvel_message[i]; 
	};
};

void jeu_reseau_connection(){
	int sock = 0;
    struct sockaddr_in serv_addr;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return;
    }

    // Configure server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(JEU_PORT);
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, ADDRESSE_SERVEUR, &serv_addr.sin_addr) <= 0) {
        perror("Invalid address/Address not supported");
        return;
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        return;
    }
    
        
    int envoie[taille_message] = {0};
   	int recu[taille_message] = {0};
   	
   	
    printf("Connécté a un serveur!\n");
   
   	envoie[0] = 1;
   	envoie[1] = 33;
   	
   	ecriture_message(envoie, 2);
   	
    send(sock, envoie, taille_message, 0);
	while(1);
}
