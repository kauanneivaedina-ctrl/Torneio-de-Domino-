#ifndef MAO_H
#define MAO_H

#include "Domino.h"

typedef struct NoMao{
    Pedra dado;
    struct NoMao* prox;
}NoMao;

typedef NoMao* Mao;

Mao* cria_mao();
int insere_pedra_mao(Mao* mao, Pedra pedra);
int remove_pedra_mao(Mao* mao, Pedra pedra);
int escolhe_pedra(Mao* mao, int ponta_esq, int ponta_dir, Pedra* pedra_escolhida);
int soma_pontos_mao(Mao* mao);
int mao_tem_pedra(Mao* mao, int lado1, int lado2);
void imprime_mao(Mao* mao);
void libera_mao(Mao* mao);

#endif