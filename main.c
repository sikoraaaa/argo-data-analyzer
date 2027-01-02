#include <stdio.h>
#include <stdlib.h>
#include "dostawy.h"
#include "plik.h"
int wczytajLiczbe(const char *komunikat)
{
    char tekst[100];
    int liczba;
    printf("%s", komunikat);
    if (fgets(tekst, sizeof(tekst), stdin) == NULL)
    {
        return 2;
    }
    if (sscanf(tekst, "%d", &liczba) != 1)
    {
        return 2;
    }
    return liczba;
}
int wczytajTekst(const char *komunikat, char *tekst, int rozmiar)
 {
    printf("%s", komunikat);
    if (fgets(tekst, rozmiar, stdin) == NULL)
    {
        return 0;
    }
    tekst[strcspn(tekst, "\n")] = '\0';
    if (tekst[0] == '\0')
    {
        return 0;
    }
    if (strlen(tekst) >= (size_t)rozmiar - 1)
    {
        return 0;
    }
    return 1;
}
int main()
{
    struct Dostawa *lista = NULL;
    const char *nazwaPliku = "dostawy.txt";
    int wybor;
    do
    {
        printf("\n===== REJESTR DOSTAW STACJI POLARNEJ =====\n");
        printf("1 Dodaj dostawe\n");
        printf("2 Wyswietl wszystkie dostawy\n");
        printf("3 Wyszukaj dostawe po numerze\n");
        printf("4 Zmien dane dostawy lub dodaj paczke\n");
        printf("5 Usun dostawe\n");
        printf("6 Filtruj dostawy po nazwie bazy\n");
        printf("7 Zapisz rejestr do pliku\n");
        printf("8 Odczytaj rejestr z pliku\n");
        printf("0 Zakoncz program\n");
        wybor = wczytajLiczbe("Wybierz opcje: ");
        switch(wybor)
        {
            case 1:
                int numer;
                int transport;
                char baza[MAX_BAZA + 2];
                numer = wczytajLiczbe("Podaj numer dostawy: ");
                if (wczytajTekst("Podaj nazwe bazy: ", baza, sizeof(baza)) == 0)
                {
                    printf("Niepoprawna nazwa bazy\n");
                    continue;
                }
                printf("Rodzaje transportu:\n");
                printf("1 - samolot\n");
                printf("2 - statek\n");
                printf("3 - pojazd ladowy\n");
                transport = wczytajLiczbe("Wybierz rodzaj transport: ");
                if (numer <= 0)
                {
                    printf("wybierz transport z zakresu 1-3!\n");
                }
                else if (strlen(baza) > MAX_BAZA)
                {
                    printf("Nazwa bazy jest za dluga!\n");
                }
                else if (transport < SAMOLOT || transport > POJAZD_LADOWY)
                {
                    printf("Niepoprawny rodzaj transportu!!\n");
                }
                else if (znajdzDostawe(lista, numer) != NULL)
                {
                    printf("Dostawa o takim numerze juz istnieje!!\n");
                }
                else
                {
                    lista = dodajDostawe(lista, numer, baza, transport);
                    printf("Dodano dostawe.\n");
                }
            case 2:
                pokazRejestr(lista);
            case 3:
                int numer;
                struct Dostawa *znaleziona;
                numer = wczytajLiczbe("Podaj numer dostawy: ");
                znaleziona = znajdzDostawe(lista, numer);
                if (znaleziona == NULL)
                {
                    printf("Nie znaleziono takiej dostawy!!\n");
                }
                else
                {
                    pokazDostawe(znaleziona);
                }
            case 4:
                int numer;
                int opcja;
                struct Dostawa *dostawa;
                char tekst[MAX_PACZKA + 2];
                numer = wczytajLiczbe("Podaj numer dostawy: ");
                dostawa = znajdzDostawe(lista, numer);
                if (dostawa == NULL)
                {
                    printf("Nie znaleziono takiej dostawy\n");
                    continue;
                }
                printf("1 Zmien nazwe bazy\n");
                printf("2 Zmien srodek transportu\n");
                printf("3 Dodaj paczke\n");
                opcja = wczytajLiczbe("Wybierz opcje: ");
                switch(opcja)
                {
                    case 1:
                        if (wczytajTekst("Podaj nowa nazwe bazy: ", tekst, sizeof(tekst)) == 1 && strlen(tekst) <= MAX_BAZA)
                        {
                            strcpy(dostawa->baza, tekst);
                            printf("Zmieniono nazwe bazy.\n");
                        }
                        else
                        {
                            printf("Niepoprawna nazwa bazy.\n");
                        }
                    case 2:
                        int transport;
                        printf("1 - samolot, 2 - statek, 3 - pojazd ladowy\n");
                        transport = wczytajLiczbe("Wybierz transport: ");
                        if (transport >= SAMOLOT && transport <= POJAZD_LADOWY)
                        {
                            dostawa->transport = transport;
                            printf("Zmieniono srodek transportu\n");
                        }
                        else
                        {
                            printf("Niepoprawny srodek transportu\n");
                        }
                    case 3:
                        if (wczytajTekst("Podaj opis paczki: ", tekst, sizeof(tekst)) == 1)
                        {
                            if (strlen(tekst) > MAX_PACZKA)
                            {
                                printf("Opis paczki jest za dlugi\n");
                            }
                            else if (dodajPaczkê(dostawa, tekst) == 1)
                            {
                                printf("Dodano paczke\n");
                            }
                            else
                            {
                                printf("Nie udalo sie dodac paczki\n");
                            }
                        }
                        else
                        {
                            printf("Niepoprawny opis paczki\n");
                        }
                    default:
                        printf("Nie ma tkiaej opcji\n")
                }
            case 5:

            default:
                printf("Nie ma takiej opcji\n")

        }
    }
}

    return 0;
}
