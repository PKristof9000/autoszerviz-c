#ifndef AUTO_H
#define AUTO_H
#include "datum.h"
#include "ugyfel.h"
//Pajor Kristóf János, DWK5NJ
typedef struct{
    char rendszam[20];
    char tipus[100];
    Datum vizsgaErvenyesseg;
    char tulajdonosId[20];
} AutoAdat;

typedef struct AutoLista{
    AutoAdat adat;
    struct AutoLista *kovetkezo;
} AutoLista;

void ujAutoFelvitel(AutoLista **autoFej, UgyfelLista *ugyfelFej);
void autoListazasa(AutoLista *fej);
void autokFelszabaditasa(AutoLista *fej);
AutoLista* autoKeresesRendszam(AutoLista *fej, const char *rendszam);

#endif // AUTO_H
