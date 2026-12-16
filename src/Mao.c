#include "../includes/Mao.h"

Mao* cria_mao() {
    Mao* mao = malloc(sizeof(Mao));
    if (mao != NULL) {
        *mao = NULL;
    }
    return mao;
}

int insere_pedra_mao(Mao* mao, Pedra p) {
    if (mao == NULL) {
        return 0;
    }

    NoMao* novo = malloc(sizeof(NoMao));
    if (novo == NULL) {
        return 0;
    }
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

static int mesma_pedra(Pedra a, Pedra b) {
    return (a.lado1 == b.lado1 && a.lado2 == b.lado2) ||
           (a.lado1 == b.lado2 && a.lado2 == b.lado1);
}

int remove_pedra_mao(Mao* mao, Pedra p) {
    if (mao == NULL || *mao == NULL) {
        return 0;
    }

    NoMao* ant = NULL;
    NoMao* atual = *mao;
    while (atual != NULL && !mesma_pedra(atual->dado, p)) {
        ant = atual;
        atual = atual->prox;
    }
    if (atual == NULL) {
        return 0;
    }

    if (ant == NULL) {
        *mao = atual->prox;
    } else {
        ant->prox = atual->prox;
    }
    free(atual);
    return 1;
}

int escolhe_pedra(Mao* mao, int esq, int dir, Pedra* escolhida) {
    if (mao == NULL || *mao == NULL || escolhida == NULL) {
        return 0;
    }

    if (esq == -1 && dir == -1) {
        NoMao* atual = *mao;
        while (atual != NULL) {
            if (atual->dado.lado1 == 6 && atual->dado.lado2 == 6) {
                *escolhida = atual->dado;
                return 1;
            }
            atual = atual->prox;
        }
        *escolhida = (*mao)->dado;
        return 1;
    }

    NoMao* atual = *mao;
    while (atual != NULL) {
        int l1 = atual->dado.lado1;
        int l2 = atual->dado.lado2;
        if (l1 == esq || l2 == esq || l1 == dir || l2 == dir) {
            *escolhida = atual->dado;
            return 1;
        }
        atual = atual->prox;
    }
    return 0;
}

int soma_pontos_mao(Mao* mao) {
    if (mao == NULL) {
        return 0;
    }

    int soma = 0;
    NoMao* atual = *mao;
    while (atual != NULL) {
        soma += atual->dado.lado1 + atual->dado.lado2;
        atual = atual->prox;
    }
    return soma;
}

void imprime_mao(Mao* mao) {
    if (mao == NULL || *mao == NULL) {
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
    if (mao == NULL) {
        return;
    }

    while (*mao != NULL) {
        NoMao* temp = *mao;
        *mao = (*mao)->prox;
        free(temp);
    }
    free(mao);
}
