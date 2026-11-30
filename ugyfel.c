#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ugyfel.h"
#include "debugmalloc.h"
//Pajor Kristóf János, DWK5NJ
static void bekerSzoveg(const char *prompt, char *buffer, int meret) {
    printf("%s: ", prompt);
    fgets(buffer, meret, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

void ujUgyfelFelvitel(UgyfelLista **fej, int *idSzamlalo) {
    UgyfelLista *uj = (UgyfelLista *)malloc(sizeof(UgyfelLista));
    if (uj == NULL){
        printf("Hiba :Memoriafoglalas sikertelen!\n");
        return;
    }

    sprintf(uj->adat.id, "U%d", (*idSzamlalo)++);
    bekerSzoveg("Adja meg az ugyfel nevet", uj->adat.nev, 100);
    bekerSzoveg("Adja meg az elerhetoseget (pl. email/telefon)", uj->adat.elerhetoseg, 256);

    uj->kovetkezo = *fej;
    *fej = uj;

    printf("Ugyfel (%s) sikeresen rogzitve: %s\n", uj->adat.id, uj->adat.nev);
}

void ugyfelekListazasa(UgyfelLista *fej){
    UgyfelLista *iter = fej;
    while (iter != NULL) {
        printf("[%s] %s (%s)\n", iter->adat.id, iter->adat.nev, iter->adat.elerhetoseg);
        iter = iter->kovetkezo;
    }
}

void ugyfelekFelszabaditasa(UgyfelLista *fej) {
    while (fej != NULL){
        UgyfelLista *temp = fej->kovetkezo;
        free(fej);
        fej = temp;
    }
}

UgyfelLista* ugyfelKeresesId(UgyfelLista *fej, const char *keresettId){
    while (fej != NULL){
        if (strcmp(fej->adat.id, keresettId) == 0) return fej;
        fej = fej->kovetkezo;
    }
    return NULL;
}
