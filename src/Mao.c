#include "../includes/Mao.h"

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

static int pedras_iguais(Pedra a, Pedra b) {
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

int escolhe_pedra(Mao* mao, int esq, int dir, Pedra* escolhida){
    if(!mao || !*mao || !escolhida) return 0;

    if (esq == -1 && dir == -1) {
        if (mao_tem_pedra(mao, 6, 6)) {
            *escolhida = (Pedra){6, 6};
        } else {
            *escolhida = (*mao)->dado;
        }
        return 1;
    }

    NoMao* atual = *mao;
    while(atual != NULL){
        if(atual->dado.lado1 == esq || atual->dado.lado1 == dir || atual->dado.lado2 == dir || atual->dado.lado2 == esq){
            *escolhida = atual->dado;
            return 1;
        }
        atual = atual->prox;
    }

    return 0;
}

int soma_pontos_mao(Mao* mao){
    if(!mao || !*mao) return 0;

    int soma = 0;
    NoMao* atual = *mao;

    while(atual != NULL){
        soma += (atual->dado.lado1 + atual->dado.lado2);
        atual = atual->prox;
    }

    return soma;
}

int mao_tem_pedra(Mao* mao, int lado1, int lado2) {
    if (!mao || !*mao) return 0;

    Pedra alvo = {lado1, lado2};
    NoMao* atual = *mao;
    while (atual != NULL) {
        if (pedras_iguais(atual->dado, alvo)) {
            return 1;
        }
        atual = atual->prox;
    }
    return 0;
}

void imprime_mao(Mao* mao) {
    if (!mao || !*mao) {
        printf("(vazia)\n");
        return;
    }

    NoMao* atual = *mao;
    while (atual != NULL) {
        printf("[%d|%d] ", atual->dado.lado1, atual->dado.lado2);
        atual = atual->prox;
    }
    printf("\n");
}

void libera_mao(Mao* mao) {
    if (!mao) return;

    NoMao* atual;
    while (*mao != NULL) {
        atual = *mao;
        *mao = (*mao)->prox;
        free(atual);
    }
    free(mao);
}