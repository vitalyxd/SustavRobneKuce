#include <stdio.h>
#include "artikli.h"

typedef enum {
	IZLAZ = 0,
	DODAJ = 1,
	ISPIS = 2,
	OBRISI = 3,
	AZURIRAJ = 4

} Izbornik;

int main() {

	int izbor = -1;

	do {

		printf("\n===== ROBNA KUCA =====\n");
		printf("1. Dodaj artikl\n");	
		printf("2. Ispisi artikle\n");
		printf("3. Obrisi artikl\n");
		printf("4. Azuriraj artikl\n");
		printf("0. Izlaz\n");

		printf("Odabir: ");
		scanf("%d", &izbor);

		switch (izbor) {	

		case DODAJ:
			dodajArtikl();
			break;

		case ISPIS:
			ispisiArtikle();
			break;

		case IZLAZ:
			printf("Izlaz iz programa.\n");
			break;

		case OBRISI:
			obrisiArtikl();
			break;
		
		case AZURIRAJ:
			azurirajArtikl();

		default:
			printf("Neispravan unos!\n");
		}

	} while (izbor != 0);

	return 0;
}