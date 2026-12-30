#ifndef DOSTAWY_H_INCLUDED
#define DOSTAWY_H_INCLUDED
#define MAX_BAZA 80
#define MAX_PACZKA 100
#define SAMOLOT 1
#define STATEK 2
#define POJAZD_LADOWY 3

struct Dostawa
{
    int numer;
    char baza[MAX_BAZA + 1];
    int transport;
    char **paczki;
    int liczbaPaczek;
    int pojemnoscPaczek;
    struct Dostawa *next;
};
struct Dostawa *dodajDostawe(struct Dostawa *lista, int numer, const char *baza, int transport);
struct Dostawa *znajdzDostawe(struct Dostawa *lista, int numer);
struct Dostawa *usunDostawe(struct Dostawa *lista, int numer);
int dodajPaczkê(struct Dostawa *dostawa, const char *opis);
void pokazDostawe(const struct Dostawa *dostawa);
void pokazRejestr(const struct Dostawa *lista);
void usunListe(struct Dostawa *lista);
struct Dostawa *filtrujBaze(const struct Dostawa *lista, const char *fragment);
#endif // DOSTAWY_H_INCLUDED
