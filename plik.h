#ifndef PLIK_H_INCLUDED
#define PLIK_H_INCLUDED
#include "dostawy.h"

int zapiszPlik(const struct Dostawa *lista, const char *nazwaPliku);
struct Dostawa *czytajPlik(const char *nazwaPliku, int *blad);

#endif // PLIK_H_INCLUDED
