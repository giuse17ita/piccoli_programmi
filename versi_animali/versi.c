/* 
 *
 * Questo file utilizza la libreria 'miniaudio' per la gestione dell'audio.
 * miniaudio è sviluppata da David Reid (mackron) ed è rilasciata sotto
 * licenza MIT o Unlicense.
 *
 * Riferimenti:
 * - miniaudio: https://github.com/mackron/miniaudio
 *
 */

#include <stdio.h>

// Scaricare il file .h per compilare
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

int riproduci(char verso[256])
{
	// stringa con la path del file da ascoltare
	// ci siamo divertiti a registrare qualche verso
	char file[256] = "./";
	size_t len = strlen(verso);
	verso[len - 1] = 0; // rimuove [enter]
	strcat(file, verso);
	strcat(file, ".mp3");

	ma_result result;
	ma_engine engine;

	result = ma_engine_init(NULL, &engine);
	if (result != MA_SUCCESS) {
		printf("\nERROR: impossibile riprodurre \n");
		return -1;
	}

	ma_sound sound;
	ma_sound_init_from_file(&engine, file, 0, NULL, NULL, &sound);
	ma_sound_start(&sound);


	// aspetta che l'audio finisca
	while (ma_sound_at_end(&sound) == 0) {}

	ma_sound_stop(&sound);
	ma_sound_uninit(&sound);
	ma_engine_uninit(&engine);
	
	return 1;
}

int main()
{
	char buff[256];

	while (1){
		printf("\e[1;1H\e[2J");
		printf("quale animale vuoi ascoltare?\n \"q\" per uscire\n");

		// cit. Perchè non usiamo scanf? Mi piace scanf!
		fgets(buff, sizeof(buff), stdin);
		if (buff[0] == 'q' && buff[1]=='\n') return 0;

		if (!riproduci(buff)) return 1;
	}
	return 0;
}

