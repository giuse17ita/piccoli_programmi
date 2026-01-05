/*
 *
 * Ispirati da un famoso gioco televisivo molto in auge in questo periodo
 * abbiamo deciso di "insegnare" un nuovo gioco al computer.
 *
 * Creato per aiutare mio figlio a prendere dimestichezza
 * con la tastiera
 *
 * Giocatore 1: inserisce una frase da indovinare e un indizio
 * Giocatore 2: inserisce una lettera alla volta per indovinare
 *
 * Il giocatore 2 può fare massimo 6 errori.
 * Ad ogni errore viene mostrata una parte dell'impiccato.
 *
 */

#include <string.h>
#include <stdio.h>

#define KNRM  "\x1B[0m"
#define KRED  "\x1B[31m"
#define KGRN  "\x1B[32m"

const char *hangman[7];

int leggilettera(char* lettere) {
	char lettera;
	scanf("%1c",&lettera);
	while (getchar() != '\n');

	// più permissivo rispetto al gioco originale,
	// se viene inserita una lettera più volte non la conteggia
	// come errore
	int i = 0;
	while (lettere[i] != '\0') {
		if (lettere[i] == lettera) {
			return 0;  // lettera già inserita
		}
		i++;
	}

	// nuova lettera
	lettere[i] = lettera;
	lettere[i + 1] = '\0';
	return 1;
}

int contaErrori(char* frase, char* lettere) {
	int errori=0;
	int i=0;
	while (lettere[i]!='\0') {
		int x=0;
		int trovato=0;
		while(frase[x]!='\0') {
			if (lettere[i]==frase[x]) {
				trovato=1;
				break;
			}
			++x;
		}
		if(!trovato) {
			errori++;
		}
		++i;
	}
	return errori;
}

// non facciamo nessun controllo sull'input, prendiamo per buono che sia stato
// inserito tutto in minuscolo
int mostra(char* frase, char* lettere,char* titolo,int* errori) {
	// cancella tutto lo schermo
	printf("\e[1;1H\e[2J");

	int continua=1;
	int i=0;
	while (frase[i]!='\n') {
		int trovato = 0;
		if (frase[i]==' ') printf(" ");
		else {
			int x=0;
			while(lettere[x]!='\0'&&!trovato) {
				if (frase[i]==lettere[x]) { 
					// mostra come lettere maiuscole
					printf("%c",lettere[x]-0x20);
					trovato = 1;
				}
				++x;
			}
			if (!trovato) {
				printf("_");
				continua = 0;
			}
		};
		i++;
	}
	printf("\n");
	printf("%s%s%s\n",KRED,&titolo[0],KNRM);
	printf("%s\n", hangman[*errori]);
	return continua;
}

int main() {
	while(1) {
		// cancella tutto lo schermo
		printf("\e[1;1H\e[2J");

		printf("%sGIOCATORE 1\n inserisci una frase:\n%s",KGRN,KNRM);

		char frase[255];

		fgets(frase, sizeof(frase), stdin);

		printf("%sGIOCATORE 1\n inserisci TITOLO:\n%s",KGRN,KNRM);

		char titolo[255];

		fgets(titolo, sizeof(titolo), stdin);

		char lettere[27];
		lettere[0]= '\0';


		int errori=0;
		while(!mostra(&frase[0],&lettere[0],&titolo[0],&errori) && errori !=6) {
			printf("%sGIOCATORE 2\n inserisci una LETTERA:\n%s",KGRN,KNRM);
			leggilettera(&lettere[0]);
			errori = contaErrori(&frase[0],&lettere[0]);
		}

		if (errori==6) printf("%sHAI PERSO!!!!!\n\n\n",KRED);
		else printf("%sHAI VINTO!!!!\n\n\n",KGRN);
		printf("%spremi invio per ricominciare!\n",KNRM);
		while( getchar() != '\n' );
	}

	return 0;
}

const char *hangman[7] = {

	/* 0 - solo palo */
	"                              \n"
		"                              \n"
		"            _________         \n"
		"            |/                \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"        ____|____             \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n",

	/* 1 - palo + testa */
	"                              \n"
		"            _________         \n"
		"            |/      |         \n"
		"            |      (_)        \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"        ____|____             \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n",

	/* 2 - testa + corpo */
	"                              \n"
		"            _________         \n"
		"            |/      |         \n"
		"            |      (_)        \n"
		"            |       |         \n"
		"            |       |         \n"
		"            |       |         \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"        ____|____             \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n",

	/* 3 - corpo + braccio dx */
	"                              \n"
		"            _________         \n"
		"            |/      |         \n"
		"            |      (_)        \n"
		"            |       |\\        \n"
		"            |       |         \n"
		"            |       |         \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"        ____|____             \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n",

	/* 4 - corpo + braccia */
	"                              \n"
		"            _________         \n"
		"            |/      |         \n"
		"            |      (_)        \n"
		"            |      /|\\       \n"
		"            |       |         \n"
		"            |       |         \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"        ____|____             \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n",

	/* 5 - una gamba */
	"                              \n"
		"            _________         \n"
		"            |/      |         \n"
		"            |      (_)        \n"
		"            |      /|\\       \n"
		"            |       |         \n"
		"            |      /          \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"        ____|____             \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n",

	/* 6 - due gambe (game over) */
	"                              \n"
		"            _________         \n"
		"            |/      |         \n"
		"            |      (_)        \n"
		"            |      /|\\       \n"
		"            |       |         \n"
		"            |      / \\       \n"
		"            |                 \n"
		"            |      GAME       \n"
		"            |      OVER       \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"            |                 \n"
		"        ____|____             \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n"
		"                              \n"
};

