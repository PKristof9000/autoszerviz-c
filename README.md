# Autószerviz nyilvántartó rendszer / Car Service Management System (C)

Konzolos autószerviz-nyilvántartó alkalmazás C nyelven, dinamikus memóriakezeléssel és fájl alapú adattárolással (BME InfoC nagy házi feladat).

A console-based car service management application written in C, featuring dynamic memory management and file persistence.

---

## Főbb funkciók / Key Features

* **Ügyfélkezelés (Client Management):** Új ügyfelek rögzítése, adatok módosítása, keresés és listázás.
* **Járműnyilvántartás (Vehicle Registry):** Autók hozzárendelése ügyfelekhez, rendszám és típus szerinti nyilvántartás.
* **Javítások és szerviztörténet (Service & Repair Logs):** Elvégzett és folyamatban lévő javítások rögzítése dátummal és költségekkel.
* **Adatperzisztencia (File Persistence):** Az adatok mentése szöveges fájlba (`szervizadatok.txt`) és automatikus visszatöltése indításkor.
* **Memóriakezelés (Memory Management):** Dinamikus adatszerkezetek használata `debugmalloc` memóriaszivárgás-ellenőrzéssel.

## Projekt felépítése / Project Structure

* `main.c` – Belépési pont és a főmenü vezérlése
* `ugyfel.c` / `ugyfel.h` – Ügyfelek kezelése és műveletei
* `auto.c` / `auto.h` – Járművek adatszerkezetei és függvényei
* `javitas.c` / `javitas.h` – Javítási munkalapok és szervizbejegyzések kezelése
* `datum.c` / `datum.h` – Dátumkezelő és validáló segédfüggvények
* `debugmalloc.h` – Memóriakezelést ellenőrző segédkönyvtár
* `felhaszdok.pdf` – Felhasználói dokumentáció (User Documentation)
* `progdok.pdf` – Programozói dokumentáció (Developer Documentation)

## Fordítás és futtatás / Build & Run

A program bármilyen szabványos C fordítóval (pl. `gcc`) lefordítható:

```bash
gcc -Wall -Werror main.c ugyfel.c auto.c javitas.c datum.c -o autoszerviz
./autoszerviz
