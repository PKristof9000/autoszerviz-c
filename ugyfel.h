#ifndef UGYFEL_H
#define UGYFEL_H
//Pajor Kristóf János, DWK5NJ
typedef struct {
    char id[20];
    char nev[100];
    char elerhetoseg[256];
} UgyfelAdat;

typedef struct UgyfelLista {
    UgyfelAdat adat;
    struct UgyfelLista *kovetkezo;
}UgyfelLista;

void ujUgyfelFelvitel(UgyfelLista **fej, int *idSzamlalo);
void ugyfelekListazasa(UgyfelLista *fej);
void ugyfelekFelszabaditasa(UgyfelLista *fej);
UgyfelLista* ugyfelKeresesId(UgyfelLista *fej, const char *keresettId);

#endif
