#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "javitas.h"
#include "debugmalloc.h"
//Pajor Kristóf János, DWK5NJ


static void bekerSzoveg(const char *prompt, char *buffer, int meret) {
    printf("%s: ", prompt);
    fgets(buffer, meret, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

void ujJavitasFelvitel(JavitasLista **javitasFej, AutoLista *autoFej){
    char rendszam[20];
    bekerSzoveg("Adja meg az auto rendszamat", rendszam, 20);

    if (autoKeresesRendszam(autoFej, rendszam) == NULL){
        printf("Hiba: Nincs ilyen auto ezzel a rendszammal!\n");
        return;
    }

    JavitasLista *uj = (JavitasLista *)malloc(sizeof(JavitasLista));
    strcpy(uj->adat.rendszam, rendszam);
    bekerSzoveg("Adja meg a javitas leirasat (pl. Olajcsere)", uj->adat.leiras, 256);

    char arStr[20];
    bekerSzoveg("Adja meg a javitas arat(Ft)", arStr, 20);
    uj->adat.ar = atoi(arStr);

    char datumStr[20];
    do {
        bekerSzoveg("Adja meg a javitas datumat (EEEE-HH-NN)", datumStr, 20);
    } while (!strToDatum(datumStr, &uj->adat.datum));

    uj->kovetkezo = *javitasFej;
    *javitasFej = uj;
    printf("Javitas (%s) sikeresen rogzitve a %s rendszamu autohoz.\n", uj->adat.leiras, uj->adat.rendszam);
}

void szervizTortenet(JavitasLista *javitasFej, AutoLista *autoFej){
    char rendszam[20];
    bekerSzoveg("Adja meg az auto rendszamat a szerviztortenethez", rendszam, 20);

    if (autoKeresesRendszam(autoFej, rendszam) ==NULL){
        printf("Nincs ilyen auto a rendszerben.\n");
        return;
    }

    printf("\n--- Szerviztortenet az autohoz: %s ---\n", rendszam);

    int talalat = 0;
    while (javitasFej != NULL){
        if (strcmp(javitasFej->adat.rendszam, rendszam) == 0){
            datumKiir(javitasFej->adat.datum);
            printf(" | %s | %d Ft\n", javitasFej->adat.leiras, javitasFej->adat.ar);
            talalat++;
        }
        javitasFej = javitasFej->kovetkezo;
    }
    if (talalat == 0){
        printf("Nincs javitasi bejegyzes ehhez az autohoz.\n");
    }
    printf("--------------------------------------------\n");
}

void javitasokFelszabaditasa(JavitasLista *fej){
    while (fej != NULL) {
        JavitasLista *temp = fej->kovetkezo;
        free(fej);
        fej= temp;
    }
}
