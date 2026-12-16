#include "../includes/Mao.h"

Mao* cria_mao() {
    Mao* nova_mao = malloc(sizeof(Mao));
    if (nova_mao != NULL) {
        *nova_mao = NULL;
    }
    return nova_mao;
}

int insere_pedra_mao(Mao* mao, Pedra pedra) {
    if (mao == NULL) {
        return 0;
    }

    NoMao* novo_no = malloc(sizeof(NoMao));
    if (novo_no == NULL) {
        return 0;
    }

    novo_no->dado = pedra;
    novo_no->prox = NULL;

    if (*mao == NULL) {
        *mao = novo_no;
    } else {
        NoMao* no_atual = *mao;
        while (no_atual->prox != NULL) {
            no_atual = no_atual->prox;
        }
        no_atual->prox = novo_no;
    }

    return 1;
}

static int pedras_iguais(Pedra primeira, Pedra segunda) {
    int mesma_ordem = (primeira.lado1 == segunda.lado1 && primeira.lado2 == segunda.lado2);
    int ordem_invertida = (primeira.lado1 == segunda.lado2 && primeira.lado2 == segunda.lado1);
    return mesma_ordem || ordem_invertida;
}

static int pedra_encaixa_na_ponta(Pedra pedra, int valor_ponta) {
    return (pedra.lado1 == valor_ponta || pedra.lado2 == valor_ponta);
}

int remove_pedra_mao(Mao* mao, Pedra pedra) {
    if (mao == NULL || *mao == NULL) {
        return 0;
    }

    NoMao* no_anterior = NULL;
    NoMao* no_atual = *mao;

    while (no_atual != NULL && !pedras_iguais(no_atual->dado, pedra)) {
        no_anterior = no_atual;
        no_atual = no_atual->prox;
    }

    if (no_atual == NULL) {
        return 0;
    }

    if (no_anterior == NULL) {
        *mao = no_atual->prox;
    } else {
        no_anterior->prox = no_atual->prox;
    }

    free(no_atual);
    return 1;
}

int escolhe_pedra(Mao* mao, int ponta_esq, int ponta_dir, Pedra* pedra_escolhida) {
    if (mao == NULL || *mao == NULL || pedra_escolhida == NULL) {
        return 0;
    }

    if (ponta_esq == -1 && ponta_dir == -1) {
        if (mao_tem_pedra(mao, 6, 6)) {
            pedra_escolhida->lado1 = 6;
            pedra_escolhida->lado2 = 6;
        } else {
            *pedra_escolhida = (*mao)->dado;
        }
        return 1;
    }

    NoMao* no_atual = *mao;
    while (no_atual != NULL) {
        int encaixa_esq = pedra_encaixa_na_ponta(no_atual->dado, ponta_esq);
        int encaixa_dir = pedra_encaixa_na_ponta(no_atual->dado, ponta_dir);
        if (encaixa_esq || encaixa_dir) {
            *pedra_escolhida = no_atual->dado;
            return 1;
        }
        no_atual = no_atual->prox;
    }

    return 0;
}

int soma_pontos_mao(Mao* mao) {
    if (mao == NULL || *mao == NULL) {
        return 0;
    }

    int soma_pontos = 0;
    NoMao* no_atual = *mao;

    while (no_atual != NULL) {
        soma_pontos += no_atual->dado.lado1 + no_atual->dado.lado2;
        no_atual = no_atual->prox;
    }

    return soma_pontos;
}

int mao_tem_pedra(Mao* mao, int lado1, int lado2) {
    if (mao == NULL || *mao == NULL) {
        return 0;
    }

    Pedra pedra_procurada;
    pedra_procurada.lado1 = lado1;
    pedra_procurada.lado2 = lado2;

    NoMao* no_atual = *mao;
    while (no_atual != NULL) {
        if (pedras_iguais(no_atual->dado, pedra_procurada)) {
            return 1;
        }
        no_atual = no_atual->prox;
    }

    return 0;
}

void imprime_mao(Mao* mao) {
    if (mao == NULL || *mao == NULL) {
        printf("(vazia)\n");
        return;
    }

    NoMao* no_atual = *mao;
    while (no_atual != NULL) {
        printf("[%d|%d] ", no_atual->dado.lado1, no_atual->dado.lado2);
        no_atual = no_atual->prox;
    }
    printf("\n");
}

void libera_mao(Mao* mao) {
    if (mao == NULL) {
        return;
    }

    NoMao* no_para_liberar;
    while (*mao != NULL) {
        no_para_liberar = *mao;
        *mao = (*mao)->prox;
        free(no_para_liberar);
    }
    free(mao);
}
