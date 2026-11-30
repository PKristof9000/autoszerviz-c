#ifndef DATUM_H
#define DATUM_H
//Pajor Kristóf János, DWK5NJ
typedef struct{
    int ev;
    int honap;
    int nap;
} Datum;

int strToDatum(const char *str, Datum *d);
void datumKiir(Datum d);

#endif
