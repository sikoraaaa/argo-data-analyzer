#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "plik.h"
int zapiszPlik(const struct Dostawa *lista, const char *nazwaPliku)
{
    FILE *plik;
    const struct Dostawa *pomocnicza;
    int liczbaDostaw = 0;
    int i;
    plik = fopen(nazwaPliku, "w");
    if (plik == NULL)
    {
        return 0;
    }
    pomocnicza = lista;
    while (pomocnicza != NULL)
    {
        liczbaDostaw++;
        pomocnicza = pomocnicza->next;
    }
    fprintf(plik, "%d\n", liczbaDostaw);
    while (lista != NULL)
    {
        fprintf(plik, "%d\n", lista->numer);
        fprintf(plik, "%s\n", lista->baza);
        fprintf(plik, "%d\n", lista->transport);
        fprintf(plik, "%d\n", lista->liczbaPaczek);
        for (i = 0; i < lista->liczbaPaczek; i++)
        {
            fprintf(plik, "%s\n", lista->paczki[i]);
        }
        lista = lista->next;
    }
    fclose(plik);
    return 1;
}
struct Dostawa *czytajPlik(const char *nazwaPliku, int *blad)
{
    FILE *plik;
    struct Dostawa *lista = NULL;
    struct Dostawa *dostawa;
    int liczbaDostaw;
    int i;
    *blad = 0;
    plik = fopen(nazwaPliku, "r");
    if (plik == NULL)
    {
        *blad = 1;
        return NULL;
    }
    if (fscanf(plik, "%d\n", &liczbaDostaw) != 1 || liczbaDostaw < 0 || liczbaDostaw > 10000)
    {
        *blad = 1;
        fclose(plik);
        return NULL;
    }
    for (i = 0; i < liczbaDostaw; i++)
    {
        int numer;
        int transport;
        int liczbaPaczek;
        int j;
        char baza[MAX_BAZA + 2];
        char opis[MAX_PACZKA + 2];
        if (fscanf(plik, "%d\n", &numer) != 1)
        {
            *blad = 1;
            break;
        }
        if (fgets(baza, sizeof(baza), plik) == NULL)
        {
            *blad = 1;
            break;
        }
        if (fscanf(plik, "%d\n%d\n", &transport, &liczbaPaczek) != 2)
        {
            *blad = 1;
            break;
        }
        baza[strcspn(baza, "\n")] = '\0';
        if (numer <= 0 || strlen(baza) == 0 || strlen(baza) > MAX_BAZA || transport < SAMOLOT || transport > POJAZD_LADOWY || liczbaPaczek < 0 || liczbaPaczek > 10000 || znajdzDostawe(lista, numer) != NULL)
        {
            *blad = 1;
            break;
        }
        lista = dodajDostawe(lista, numer, baza, transport);
        dostawa = znajdzDostawe(lista, numer);
        if (dostawa == NULL)
        {
            *blad = 1;
            break;
        }
        for (j = 0; j < liczbaPaczek; j++)
        {
            if (fgets(opis, sizeof(opis), plik) == NULL)
            {
                *blad = 1;
                break;
            }
            opis[strcspn(opis, "\n")] = '\0';
            if (dodajPaczkê(dostawa, opis) == 0)
            {
                *blad = 1;
                break;
            }
        }
        if (*blad == 1)
        {
            break;
        }
    }
    fclose(plik);
    if (*blad == 1)
    {
        usunListe(lista);
        return NULL;
    }
    return lista;
}
