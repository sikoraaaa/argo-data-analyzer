#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct Dostawa *znajdzDostawe(struct Dostawa *lista, int numer)
{
    while (lista != NULL)
    {
        if (lista->numer == numer)
        {
            return lista;
        }
        lista = lista->next;
    }
    return NULL;
}
struct Dostawa *dodajDostawe(struct Dostawa *lista, int numer, const char *baza, int transport)
{
    struct Dostawa *nowa;
    struct Dostawa *ostatnia;
    if (numer <= 0 || baza == NULL || baza[0] == '\0')
    {
        return lista;
    }
    if (strlen(baza) > MAX_BAZA)
    {
        return lista;
    }
    if (transport < SAMOLOT || transport > POJAZD_LADOWY)
    {
        return lista;
    }
    if (znajdzDostawe(lista, numer) != NULL)
    {
        return lista;
    }
    nowa = malloc(sizeof(struct Dostawa));
    if (nowa == NULL)
    {
        printf("Brak pamieci, nie dodano dostawy\n");
        return lista;
    }
    nowa->numer = numer;
    strcpy(nowa->baza, baza);
    nowa->transport = transport;
    nowa->paczki = NULL;
    nowa->liczbaPaczek = 0;
    nowa->pojemnoscPaczek = 0;
    nowa->next = NULL;
    if (lista == NULL)
    {
        return nowa;
    }
    ostatnia = lista;
    while (ostatnia->next != NULL)
    {
        ostatnia = ostatnia->next;
    }
    ostatnia->next = nowa;
    return lista;
}
int dodajPaczke(struct Dostawa *dostawa, const char *opis)
{
    char **nowaTablica;
    char *kopiaOpisu;
    int nowaPojemnosc;
    if (dostawa == NULL || opis == NULL || opis[0] == '\0')
    {
        return 0;
    }
    if (strlen(opis) > MAX_PACZKA)
    {
        return 0;
    }
    if (dostawa->liczbaPaczek == dostawa->pojemnoscPaczek)
    {
        if (dostawa->pojemnoscPaczek == 0)
        {
            nowaPojemnosc = 2;
        }
        else
        {
            nowaPojemnosc = dostawa->pojemnoscPaczek * 2;
        }
        nowaTablica = realloc(dostawa->paczki, nowaPojemnosc * sizeof(char *));
        if (nowaTablica == NULL)
        {
            return 0;
        }
        dostawa->paczki = nowaTablica;
        dostawa->pojemnoscPaczek = nowaPojemnosc;
    }
    kopiaOpisu = malloc(strlen(opis) + 1);
    if (kopiaOpisu == NULL)
    {
        return 0;
    }
    strcpy(kopiaOpisu, opis);
    dostawa->paczki[dostawa->liczbaPaczek] = kopiaOpisu;
    dostawa->liczbaPaczek++;
    return 1;
}
void pokazDostawe(const struct Dostawa *dostawa)
{
    int i;
    if (dostawa == NULL)
    {
        return;
    }
    printf("\nNumer dostawy: %d\n", dostawa->numer);
    printf("Baza nadawcza: %s\n", dostawa->baza);
    if (dostawa->transport == SAMOLOT)
    {
        printf("Rodzaj transportu: samolot\n");
    }
    else if (dostawa->transport == STATEK)
    {
        printf("Rodzaj transportu: statek\n");
    }
    else
    {
        printf("Rodzaj trasnportu: pojazd ladowy\n");
    }
    printf("Paczki:\n");
    if (dostawa->liczbaPaczek == 0)
    {
        printf("  Brak paczek\n");
    }
    for (i = 0; i < dostawa->liczbaPaczek; i++)
    {
        printf("  %d. %s\n", i + 1, dostawa->paczki[i]);
    }
}
void pokazRejestr(const struct Dostawa *lista)
{
    if (lista == NULL)
    {
        printf("Rejestr jest pusty\n");
        return;
    }
    while (lista != NULL)
    {
        pokazDostawe(lista);
        lista = lista->next;
    }
}
struct Dostawa *usunDostawe(struct Dostawa *lista, int numer)
{
    int i;
    struct Dostawa *aktualna = lista;
    struct Dostawa *poprzednia = NULL;
    while (aktualna != NULL && aktualna->numer != numer)
    {
        poprzednia = aktualna;
        aktualna = aktualna->next;
    }
    if (aktualna == NULL)
    {
        return lista;
    }
    for (i = 0; i < aktualna->liczbaPaczek; i++)
    {
        free(aktualna->paczki[i]);
    }
    free(aktualna->paczki);
    if (poprzednia == NULL)
    {
        lista = aktualna->next;
    }
    else
    {
        poprzednia->next = aktualna->next;
    }
    free(aktualna);
    return lista;
}
void usunListe(struct Dostawa *lista)
{
    int i;
    struct Dostawa *nastepna;
    while (lista != NULL)
    {
        nastepna = lista->next;
        for (i = 0; i < lista->liczbaPaczek; i++)
        {
            free(lista->paczki[i]);
        }
        free(lista->paczki);
        free(lista);
        lista = nastepna;
    }
}
int sprawdzFragment(const char *nazwa, const char *fragment)
{
    int i;
    char malaNazwa[MAX_BAZA + 1];
    char malyFragment[MAX_BAZA + 1];
    strcpy(malaNazwa, nazwa);
    strcpy(malyFragment, fragment);
    for (i = 0; malaNazwa[i] != '\0'; i++)
    {
        malaNazwa[i] = (char)tolower((unsigned char)malaNazwa[i]);
    }
    for (i = 0; malyFragment[i] != '\0'; i++)
    {
        malyFragment[i] = (char)tolower((unsigned char)malyFragment[i]);
    }
    if (strstr(malaNazwa, malyFragment) != NULL)
    {
        return 1;
    }
    return 0;
}
struct Dostawa *filtrujBaze(const struct Dostawa *lista, const char *fragment)
{
    int i;
    struct Dostawa *wynik = NULL;
    struct Dostawa *nowaDostawa;
    while (lista != NULL)
    {
        if (sprawdzFragment(lista->baza, fragment))
        {
            wynik = dodajDostawe(wynik, lista->numer, lista->baza, lista->transport);
            nowaDostawa = znajdzDostawe(wynik, lista->numer);
            for (i = 0; i < lista->liczbaPaczek; i++)
            {
                if (dodajPaczkê(nowaDostawa, lista->paczki[i]) == 0)
                {
                    usunListe(wynik);
                    return NULL;
                }
            }
        }
        lista = lista->next;
    }
    return wynik;
}
