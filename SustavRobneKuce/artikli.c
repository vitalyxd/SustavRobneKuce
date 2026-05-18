#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "artikli.h"

Artikl* artikli = NULL;
int brojArtikala = 0;

int generirajID() {

	FILE* fp = fopen("artikli.txt", "r");

	if (fp == NULL) {
		return 1;
	}

	Artikl temp;
	int zadnjiID = 0;

	while (fscanf(fp,"%d|%49[^|]|%f|%d|%29[^\n]\n", &temp.id, temp.naziv, &temp.cijena, &temp.kolicina, temp.kategorija) == 5) {

		zadnjiID = temp.id;
	}

	fclose(fp);

	return zadnjiID + 1;
}

void dodajArtikl() {

	FILE* fp = fopen("artikli.txt", "a");

	if (fp == NULL) {
		perror("Greska kod otvaranja datoteke");
		return;
	}

	Artikl novi;

	novi.id = generirajID();

	printf("Dodijeljen ID: %d\n", novi.id);

	printf("Unesi naziv: ");
	scanf(" %49[^\n]", novi.naziv);

	printf("Unesi cijenu: ");
	scanf("%f", &novi.cijena);

	printf("Unesi kolicinu: ");
	scanf("%d", &novi.kolicina);

	printf("Unesi kategoriju: ");
	scanf(" %29[^\n]", novi.kategorija);

	fprintf(fp, "%d|%s|%.2f|%d|%s\n",novi.id, novi.naziv, novi.cijena, novi.kolicina, novi.kategorija);

	fclose(fp);

	printf("\nArtikl uspjesno spremljen!\n");
}

void ispisiArtikle() {

	FILE* fp = fopen("artikli.txt", "r");

	if (fp == NULL) {
		perror("Greska kod citanja datoteke");
		return;
	}

	Artikl p;

	while (fscanf(fp,"%d|%49[^|]|%f|%d|%29[^\n]\n", &p.id, p.naziv, &p.cijena, &p.kolicina, p.kategorija) == 5) {

		printf("\nID: %d", p.id);
		printf("\nNaziv: %s", p.naziv);
		printf("\nCijena: %.2f eur", p.cijena);
		printf("\nKolicina: %d", p.kolicina);
		printf("\nKategorija: %s\n", p.kategorija);
	}

	fclose(fp);
}

void obrisiArtikl() {

	FILE* fp = fopen("artikli.txt", "r");

	if (fp == NULL) {
		perror("Greska kod otvaranja datoteke");
		return;
	}

	FILE* temp = fopen("temp.txt", "w");

	if (temp == NULL) {
		perror("Greska kod kreiranja temp datoteke");
		fclose(fp);
		return;
	}

	int idZaBrisanje;
	int pronaden = 0;

	printf("Unesi ID artikla za brisanje: ");
	scanf("%d", &idZaBrisanje);

	Artikl p;

	while (fscanf(fp,"%d|%49[^|]|%f|%d|%29[^\n]\n",&p.id, p.naziv, &p.cijena, &p.kolicina, p.kategorija) == 5) {

		if (p.id == idZaBrisanje) {
			pronaden = 1;
			continue;
		}

		fprintf(temp,"%d|%s|%.2f|%d|%s\n",p.id, p.naziv, p.cijena, p.kolicina, p.kategorija);
	}

	fclose(fp);
	fclose(temp);

	remove("artikli.txt");
	rename("temp.txt", "artikli.txt");

	if (pronaden) {
		printf("Artikl uspjesno obrisan!\n");
	}
	else {
		printf("Artikl nije pronaden!\n");
	}
}

void azurirajArtikl() {

	FILE* fp = fopen("artikli.txt", "r");
	if (fp == NULL) {
		perror("Greska kod otvaranja datoteke");
		return;
	}

	FILE* temp = fopen("temp.txt", "w");
	if (temp == NULL) {
		perror("Greska kod kreiranja temp datoteke");
		fclose(fp);
		return;
	}

	int id;
	int pronaden = 0;

	printf("Unesi ID artikla za azuriranje: ");
	scanf("%d", &id);

	Artikl p;

	while (fscanf(fp,"%d|%49[^|]|%f|%d|%29[^\n]\n",&p.id, p.naziv, &p.cijena, &p.kolicina, p.kategorija) == 5) {

		if (p.id == id) {

			pronaden = 1;

			printf("\nArtikl pronaden! Unesi nove podatke:\n");

			printf("Novi naziv: ");
			scanf(" %49[^\n]", p.naziv);

			printf("Nova cijena: ");
			scanf("%f", &p.cijena);

			printf("Nova kolicina: ");
			scanf("%d", &p.kolicina);

			printf("Nova kategorija: ");
			scanf(" %29[^\n]", p.kategorija);
		}

		fprintf(temp,"%d|%s|%.2f|%d|%s\n", p.id, p.naziv, p.cijena, p.kolicina, p.kategorija);
	}

	fclose(fp);
	fclose(temp);

	remove("artikli.txt");
	rename("temp.txt", "artikli.txt");

	if (pronaden)
		printf("\nArtikl uspjesno azuriran!\n");
	else
		printf("\nArtikl nije pronaden!\n");
}