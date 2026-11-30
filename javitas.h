#ifndef JAVITAS_H
#define JAVITAS_H
#include "datum.h"
#include "auto.h"
//Pajor Kristóf János, DWK5NJ
typedef struct {
    char rendszam[20];
    Datum datum;
    char leiras[256];
    int ar;
} JavitasAdat;

typedef struct JavitasLista {
    JavitasAdat adat;
    struct JavitasLista *kovetkezo;
} JavitasLista;

void ujJavitasFelvitel(JavitasLista **javitasFej, AutoLista *autoFej);
void szervizTortenet(JavitasLista *javitasFej, AutoLista *autoFej);
void javitasokFelszabaditasa(JavitasLista *fej);

#endif // JAVITAS_H
