#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ugyfel.h"
#include "auto.h"
#include "javitas.h"
#include "datum.h"
#include "debugmalloc.h"
//Pajor Kristóf János, DWK5NJ

const char *FAJLNEV = "szervizadatok.txt";

void mentes(UgyfelLista *u, AutoLista *a, JavitasLista *j) {
    FILE *f = fopen(FAJLNEV, "w");
    if (!f) {
        printf("Hiba: A Fajl nem irhato!\n");
        return;
    }

    while (u){
        fprintf(f, "UGYFEL %s|%s|%s\n", u->adat.id, u->adat.nev, u->adat.elerhetoseg);
        u = u->kovetkezo;
    }

    while (a){
        fprintf(f, "AUTO %s %s|%s|%d-%02d-%02d\n", a->adat.tulajdonosId, a->adat.rendszam, a->adat.tipus, a->adat.vizsgaErvenyesseg.ev, a->adat.vizsgaErvenyesseg.honap, a->adat.vizsgaErvenyesseg.nap);
        a = a->kovetkezo;
    }

    while (j){
        fprintf(f, "JAVITAS %s|%d-%02d-%02d|%s|%d\n", j->adat.rendszam, j->adat.datum.ev, j->adat.datum.honap, j->adat.datum.nap, j->adat.leiras, j->adat.ar);
        j = j->kovetkezo;
    }

    fclose(f);
    printf("Adatok sikeresen elmentve a fajlba.\n");
}

void betoltes(UgyfelLista **uFej, AutoLista **aFej, JavitasLista **jFej, int *idSzamlalo) {
    FILE *f = fopen(FAJLNEV, "r");
    if (!f) {
        printf("Nincs mentett adat, uj adatbazis indul.\n");
        return;
    }

    char sor[1024];
    int maxId = 0;

    while (fgets(sor, sizeof(sor), f)){
        sor[strcspn(sor, "\n")] = 0;

        if (strncmp(sor, "UGYFEL ", 7) == 0){
            UgyfelLista *uj = malloc(sizeof(UgyfelLista));
            sscanf(sor, "UGYFEL %[^|]|%[^|]|%[^\n]", uj->adat.id, uj->adat.nev, uj->adat.elerhetoseg);
                uj -> kovetkezo = *uFej; *uFej = uj;

                int aktId = atoi(uj->adat.id + 1);
                if (aktId > maxId) maxId = aktId;

        } else if (strncmp(sor, "AUTO ", 5) == 0){
            AutoLista *uj = malloc(sizeof(AutoLista));
            char dStr[20];
            sscanf(sor, "AUTO %s %[^|]|%[^|]|%s", uj->adat.tulajdonosId, uj->adat.rendszam, uj->adat.tipus, dStr);
            strToDatum(dStr, &uj->adat.vizsgaErvenyesseg);
            uj->kovetkezo = *aFej; *aFej = uj;

        } else if (strncmp(sor, "JAVITAS ", 8) == 0){
            JavitasLista *uj = malloc(sizeof(JavitasLista));
            char dStr[20];
            sscanf(sor, "JAVITAS %[^|]|%[^|]|%[^|]|%d", uj->adat.rendszam, dStr, uj->adat.leiras, &uj->adat.ar);
            strToDatum(dStr, &uj->adat.datum);
            uj->kovetkezo = *jFej; *jFej = uj;
        }
    }
    fclose(f);
    *idSzamlalo = maxId + 1;
    printf("Adatok sikeresen betoltve.\n");
}

int main()
{
    UgyfelLista *ugyfelek =NULL;
    AutoLista *autok = NULL;
    JavitasLista *javitasok = NULL;
    int kovetkezoId = 1;

    betoltes(&ugyfelek, &autok, &javitasok, &kovetkezoId);

    int valasztas=0;
    char buffer[10];

    while (valasztas != 6){
        printf("\n=== Autoszerviz ===\n");
        printf("1. Uj ugyfel rogzitese\n");
        printf("2. Uj auto rogzitese\n");
        printf("3. Javitas rogzitese\n");
        printf("4. Szerviztortenet lekerdezese\n");
        printf("5. Adatok mentese fajlba\n");
        printf("6. Kilepes\n");
        printf("Valasszon menupontot (1-6): ");

        if (fgets(buffer, 10, stdin)) valasztas = atoi(buffer);

        switch (valasztas) {
            case 1:
                ujUgyfelFelvitel(&ugyfelek, &kovetkezoId);
                break;
            case 2:
                ujAutoFelvitel(&autok, ugyfelek);
                break;
            case 3:
                ujJavitasFelvitel(&javitasok, autok);
                break;
            case 4:
                szervizTortenet(javitasok, autok);
                break;
            case 5:
                mentes(ugyfelek, autok, javitasok);
                break;
            case 6:
                mentes(ugyfelek, autok, javitasok);
                ugyfelekFelszabaditasa(ugyfelek);
                autokFelszabaditasa(autok);
                javitasokFelszabaditasa(javitasok);
                printf("Kilepes...\n");
                break;
            default:
                printf("\nErvenytelen valasztas (1-6)! Kerem, probalja ujra.\n");

        }
    }
    return 0;
}
