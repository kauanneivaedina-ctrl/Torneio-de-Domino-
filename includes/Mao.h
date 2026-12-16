#ifndef MAO_H_H
#define MAO_H_H

#include "Domino.h"

typedef struct NoMao{
    Pedra dado;
    struct NoMao* prox;
}NoMao;

typedef NoMao* Mao;

Mao* cria_mao();
int insere_pedra_mao(Mao* mao, Pedra p);
int remove_pedra_mao(Mao* mao, Pedra p);
int pedras_iguais(Pedra a, Pedra b);
int escolhe_pedra(Mao* mao, int esq, int dir, Pedra* escolhida);
int soma_pontos_mao(Mao* mao);
void imprime_mao(Mao* mao);
void libera_mao(Mao* mao);

#endif