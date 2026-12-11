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

int pedras_iguais(Pedra a, Pedra b) {
    return (a.lado1 == b.lado1 && a.lado2 == b.lado2) ||
           (a.lado1 == b.lado2 && a.lado2 == b.lado1);
}

int remove_pedra_mao(Mao* mao, Pedra p) {
    if (!mao || !*mao) return 0;

    NoMao* anterior = NULL;
    NoMao* atual = *mao;

    while (atual != NULL && !pedras_iguais(atual->dado, p)) {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual == NULL) return 0;

    if (anterior == NULL)
        *mao = atual->prox;
    else
        anterior->prox = atual->prox;

    free(atual);
    return 1;
}