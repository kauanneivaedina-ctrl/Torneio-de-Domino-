#include "../includes/Mesa.h"

static void vira_pedra(Pedra* pedra) {
    int lado_temporario = pedra->lado1;
    pedra->lado1 = pedra->lado2;
    pedra->lado2 = lado_temporario;
}

static NoMesa* ultimo_no_mesa(Mesa* mesa) {
    if (mesa == NULL || *mesa == NULL) {
        return NULL;
    }

    NoMesa* no_atual = *mesa;
    while (no_atual->prox != NULL) {
        no_atual = no_atual->prox;
    }
    return no_atual;
}

Mesa* cria_mesa() {
    Mesa* nova_mesa = malloc(sizeof(Mesa));
    if (nova_mesa != NULL) {
        *nova_mesa = NULL;
    }
    return nova_mesa;
}

int joga_na_esquerda(Mesa* mesa, Pedra pedra) {
    if (mesa == NULL) {
        return 0;
    }

    if (*mesa != NULL) {
        int valor_ponta = (*mesa)->dado.lado1;

        if (pedra.lado1 == valor_ponta) {
            vira_pedra(&pedra);
        } else if (pedra.lado2 != valor_ponta) {
            return 0;
        }
    }

    NoMesa* novo_no = malloc(sizeof(NoMesa));
    if (novo_no == NULL) {
        return 0;
    }

    novo_no->dado = pedra;
    novo_no->ant = NULL;
    novo_no->prox = *mesa;

    if (*mesa != NULL) {
        (*mesa)->ant = novo_no;
    }
    *mesa = novo_no;

    return 1;
}

int joga_na_direita(Mesa* mesa, Pedra pedra) {
    if (mesa == NULL) {
        return 0;
    }

    NoMesa* ultimo_no = ultimo_no_mesa(mesa);

    if (ultimo_no != NULL) {
        int valor_ponta = ultimo_no->dado.lado2;

        if (pedra.lado2 == valor_ponta) {
            vira_pedra(&pedra);
        } else if (pedra.lado1 != valor_ponta) {
            return 0;
        }
    }

    NoMesa* novo_no = malloc(sizeof(NoMesa));
    if (novo_no == NULL) {
        return 0;
    }

    novo_no->dado = pedra;
    novo_no->prox = NULL;

    if (*mesa == NULL) {
        novo_no->ant = NULL;
        *mesa = novo_no;
    } else {
        ultimo_no->prox = novo_no;
        novo_no->ant = ultimo_no;
    }

    return 1;
}

int ponta_esquerda(Mesa* mesa) {
    if (mesa == NULL || *mesa == NULL) {
        return -1;
    }

    return (*mesa)->dado.lado1;
}

int ponta_direita(Mesa* mesa) {
    NoMesa* ultimo_no = ultimo_no_mesa(mesa);
    if (ultimo_no == NULL) {
        return -1;
    }

    return ultimo_no->dado.lado2;
}

void imprime_mesa(Mesa* mesa) {
    if (mesa == NULL || *mesa == NULL) {
        printf("(Mesa vazia)\n");
        return;
    }

    NoMesa* no_atual = *mesa;
    while (no_atual != NULL) {
        printf("[%d|%d] ", no_atual->dado.lado1, no_atual->dado.lado2);
        no_atual = no_atual->prox;
    }
    printf("\n");
}

void libera_mesa(Mesa* mesa) {
    if (mesa == NULL) {
        return;
    }

    NoMesa* no_para_liberar;
    while (*mesa != NULL) {
        no_para_liberar = *mesa;
        *mesa = (*mesa)->prox;
        free(no_para_liberar);
    }
    free(mesa);
}
