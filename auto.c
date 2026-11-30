#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "auto.h"
#include "debugmalloc.h"
//Pajor Kristóf János, DWK5NJ
static void bekerSzoveg(const char *prompt, char *buffer, int meret) {
    printf("%s: ", prompt);
    fgets(buffer, meret, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

void ujAutoFelvitel(AutoLista **autoFej, UgyfelLista *ugyfelFej) {
    char tulajId[20];
    bekerSzoveg("Tulajdonos ID (pl. U1)", tulajId, 20);

    if (ugyfelKeresesId(ugyfelFej, tulajId) == NULL){
        printf("Hiba: Nincs ilyen ugyfel!\n");
        return;
    }

    AutoLista *uj = (AutoLista *)malloc(sizeof(AutoLista));
    if (!uj) return;

    strcpy(uj->adat.tulajdonosId, tulajId);
    bekerSzoveg("Rendszam", uj->adat.rendszam, 20);
    bekerSzoveg("Tipus", uj->adat.tipus, 100);

    char datumStr[20];
    do {
        bekerSzoveg("Vizsga (EEEE-HH-NN)", datumStr, 20);
    } while (!strToDatum(datumStr, &uj->adat.vizsgaErvenyesseg));

    uj->kovetkezo = *autoFej;
    *autoFej = uj;
    printf("Auto rogzitve.\n");
}

void autokFelszabaditasa(AutoLista *fej) {
    while (fej != NULL){
        AutoLista *temp = fej->kovetkezo;
        free(fej);
        fej = temp;
    }
}

AutoLista* autoKeresesRendszam(AutoLista *fej, const char *rendszam){
    while (fej != NULL){
        if (strcmp(fej->adat.rendszam, rendszam) == 0) return fej;
        fej = fej->kovetkezo;
    }
    return NULL;
}
