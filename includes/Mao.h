#ifndef MAO_H
#define MAO_H

#include "Domino.h"

// Nó da lista encadeada Mão
typedef struct NoMao{
    Pedra dado;
    struct NoMao* prox;
}NoMao;

typedef NoMao* Mao;

Mao* cria_mao();
int insere_pedra_mao(Mao* mao, Pedra p);
int remove_pedra_mao(Mao* mao, Pedra p);
int escolhe_pedra(Mao* mao, int esq, int dir, Pedra* escolhida);
int soma_pontos_mao(Mao* mao);
int mao_tem_pedra(Mao* mao, int lado1, int lado2);
void imprime_mao(Mao* mao);
void libera_mao(Mao* mao);

#endif