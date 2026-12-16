#ifndef MESA_H
#define MESA_H

#include "Domino.h"

typedef struct NoMesa{
    Pedra dado;
    struct NoMesa* prox, *ant;
}NoMesa;

typedef NoMesa* Mesa;

Mesa* cria_mesa();
int joga_na_esquerda(Mesa* mesa, Pedra pedra);
int joga_na_direita(Mesa* mesa, Pedra pedra);
int ponta_esquerda(Mesa* mesa);
int ponta_direita(Mesa* mesa);
void imprime_mesa(Mesa* mesa);
void libera_mesa(Mesa* mesa);

#endif