#include "includes/Mao.h"

Mao* cria_mao(){
    Mao* nova = malloc(sizeof(Mao));
    if(nova != NULL) *nova = NULL;
    return nova;
}

int insere_pedra_mao(Mao* mao, Pedra p){
    if (!mao) return 0;

    NoMao* novo = malloc(sizeof(NoMao));
    if (!novo) return 0;

    novo->dado = p;
    novo->prox = NULL;

    if (*mao == NULL) {
        *mao = novo;
    } else {
        NoMao* atual = *mao;
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = novo;
    }

    return 1;
}