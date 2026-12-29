#include <stdio.h>
#include <stdlib.h>
#include "dostawy.h"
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
    printf("Hello world!\n");
    return 0;
}
