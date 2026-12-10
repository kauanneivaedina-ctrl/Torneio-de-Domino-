#include "Domino.h"

//No da lista encadeada Mao
typedef struct No{
    Pedra dado;
    No* prox;
}No;

typedef No* Mao;

Mao* cria_mao();
int insere_pedra_mao(Mao* mao, Pedra p);