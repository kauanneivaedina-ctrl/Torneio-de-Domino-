#ifndef RODAJOGADORES_H
#define RODAJOGADORES_H

#include "Domino.h"

typedef struct NoRoda{
    int codigo;
    int indiceMao;
    struct NoRoda* prox;
}NoRoda;

typedef NoRoda* Roda;

Roda* cria_roda();
int insere_na_roda(Roda* roda, int codigo_jogador);
int jogador_da_vez(Roda* roda);
int passa_vez(Roda* roda);
int indice_jogador_da_vez(Roda* roda);
int tamanho_roda(Roda* roda);
void libera_roda(Roda* roda);

#endif