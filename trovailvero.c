/*
 * Gioco delle Parole Numerate
 * Suggerito e ideato da mio figlio
 *
 * Ad alcune parole vengono assegnati dei valori numerici.
 * Il giocatore riceve due parole e deve calcolare la somma
 * dei loro valori.
 *
 * Esempio: se CASA = 5 e SOLE = 3,
 * allora CASA + SOLE = 8.
 *
 * Un gioco semplice di memoria e calcolo rapido che mette
 * alla prova la capacità di ricordare le associazioni tra
 * parole e numeri.
 *
 * ------------------
 * 
 * la prima chiamata a funzione,
 * i programmini scritti da qualcun'altro lol
 *
 */

// ci fa usare exit
#include <stdlib.h>
// ci fa usare printf e scanf
#include <stdio.h>
// ci fa usare strcmp
#include <string.h>

#define KNRM  "\x1B[0m"
#define KRED  "\x1B[31m"
#define KGRN  "\x1B[32m"

/*
 * la prima versione del gioco aveva sollo le parole di riga 1
 *
 * 1:  |pantalone|scarpa|testa	    |maglietta|faccia|capelli|
 * 2:  |         |shadow|supersonic |         |sonic |nacolz |
 * val |    3    |  5   |   10      |   2     |  1   |   4   |
 *
 * la riga 2 è stata aggiunta successivamente,
 * quando leggevamo la "cosa" avevamo un errore, trovato in pochissimo 
 * tempo da mio figlio! char cosa[10] con l'aggiunta di spersonic non bastava più
 *
 */
int dillo(char* parte) {
	if (!strcmp(parte,"pantalone")) return 3;
	if (!strcmp(parte,"scarpa") || !strcmp(parte,"shadow")) return 5;
	if (!strcmp(parte,"testa") || !strcmp(parte,"supersonic")) return 10;
	if (!strcmp(parte,"maglietta")) return 2;
	if (!strcmp(parte,"faccia") || !strcmp(parte,"sonic")) return 1;
	if (!strcmp(parte,"capelli") || !strcmp(parte, "nacolz")) return 4;

	printf("%sHAI SBAGLIATO A SCRIVERE!\n",KRED);
	exit(1);
}

int main() {

	int totale = 0;
	char cosa[11];

	printf("%sPRIMA COSA:\n%s",KGRN,KNRM);
	scanf("%10s",cosa);
	totale += dillo(cosa);

	printf("%sSECONDA COSA:\n%s",KGRN,KNRM);
	scanf("%10s",cosa);
	totale += dillo(cosa);

	printf("\n\nTOTALE: %s%d\n\n",KRED,totale);
	return 0;
}
