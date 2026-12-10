#ifndef RODAJOGADORES_H
#define RODAJOGADORES_H

#include "Domino.h"

//No da lista circular RodaJogadores.
typedef struct NoRoda{
    Jogador dado;
    struct NoRoda* prox;
}NoRoda;

typedef NoRoda* Roda;

Roda* cria_roda();
int insere_na_roda(Roda* r, int codigoJogador);

#endif