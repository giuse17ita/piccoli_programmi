/*
 * Primo programma per introdurre
 * il mio piccolo figlio alla programmazione.
 * Introduzione a piccoli concetti chiave
 * ha capito benisimmo:
 *
 * contenitori
 * 	int per i numeri
 * 	char per le lettere
 *
 * include per usare i programmi scritti da qualcun'altro
 * 	printf per scrivere
 * 	scanf per leggere
 * 	atoi per cambiare contenitore
 *
 * return del main
 *
 * if e do while ancora non chiari
 */

#include <stdlib.h>
#include <stdio.h>

#define KNRM  "\x1B[0m"
#define KRED  "\x1B[31m"
#define KGRN  "\x1B[32m"

int main() {

	// cancella tutto lo schermo
	printf("\e[1;1H\e[2J");

	printf("%sDAMMI UN NUMERO!%s\n",KRED,KNRM);
	char input[10];

	// leggiamo i primi 9 caratteri + \0, oltre viene tagliato
	scanf("%9s",input);

	// controlliamo ogni carattere dell'input, devono essere cifre
	// le cifre in ASCCI vanno dal 47 al 57
	int i = 0;
	do {
		if (input[i] < 47 || input[i] > 57) {
			printf("%sNon hai inserito un numero!\n", KRED);
			return 1;
		}
		i++;
	} while(input[i]!='\0');

	// cambiamo contenitore
	int num = atoi(input);

	// usiamo il modulo, questo sconosciuto
	int resto;
	resto = num % 2;

	printf("%s%d è %s",KNRM,num,KGRN);

	// vediamo altri operatori di confronto
	if (resto == 0) printf("PARI!\n");
	if (resto != 0) printf("DISPARI!\n");

	printf("\n\n");

	return 0;
}
