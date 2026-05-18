#ifndef ARTIKLI_H
#define ARTIKLI_H

#define MAX_NAZIV 50
#define MAX_KATEGORIJA 30

typedef struct {
	int id;
	char naziv[MAX_NAZIV];
	float cijena;
	int kolicina;
	char kategorija[MAX_KATEGORIJA];
} Artikl;

int generirajID();
void obrisiArtikl();


void dodajArtikl();
void ispisiArtikle();

#endif