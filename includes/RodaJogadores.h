#ifndef RODAJOGADORES_H
#define RODAJOGADORES_H

#include "Domino.h"

typedef struct NoRoda {
    int codigo;
    int indiceMao;
    struct NoRoda* prox;
} NoRoda;

typedef NoRoda* Roda;

Roda* cria_roda();
int insere_na_roda(Roda* r, int codigoJogador);
int jogador_da_vez(Roda* r);
int passa_vez(Roda* r);
void libera_roda(Roda* r);

#endif
