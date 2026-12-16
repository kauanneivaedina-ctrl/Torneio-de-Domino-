#ifndef MESA_H
#define MESA_H

#include "Domino.h"

typedef struct NoMesa {
    Pedra dado;
    struct NoMesa* ant;
    struct NoMesa* prox;
} NoMesa;

typedef NoMesa* Mesa;

Mesa* cria_mesa();
int joga_na_esquerda(Mesa* m, Pedra p);
int joga_na_direita(Mesa* m, Pedra p);
int ponta_esquerda(Mesa* m);
int ponta_direita(Mesa* m);
void imprime_mesa(Mesa* m);
void libera_mesa(Mesa* m);
void imprime_contagem_mesa(Mesa* m);

#endif
