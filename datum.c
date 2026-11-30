#include <stdio.h>
#include "datum.h"
#include "debugmalloc.h"
//Pajor Kristóf János, DWK5NJ
int strToDatum(const char *str, Datum *d){
    if (sscanf(str, "%d-%d-%d", &d->ev, &d->honap, &d->nap) != 3){
        return 0;
    }
    if (d->honap < 1 || d->honap > 12 || d->nap < 1 || d->nap > 31) {
        return 0;
    }
    return 1;
}

void datumKiir(Datum d){
    printf("%d-%02d-%02d", d.ev, d.honap, d.nap);
}
