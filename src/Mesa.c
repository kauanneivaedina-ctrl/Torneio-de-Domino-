#include "../includes/Mesa.h"

static void vira_pedra(Pedra* p) {
    int temp = p->lado1;
    p->lado1 = p->lado2;
    p->lado2 = temp;
}

Mesa* cria_mesa() {
    Mesa* m = malloc(sizeof(Mesa));
    if (m != NULL) {
        *m = NULL;
    }
    return m;
}

int joga_na_esquerda(Mesa* m, Pedra p) {
    if (m == NULL) {
        return 0;
    }

    if (*m != NULL) {
        int ponta = (*m)->dado.lado1;
        if (p.lado1 == ponta) {
            vira_pedra(&p);
        } else if (p.lado2 != ponta) {
            return 0;
        }
    }

    NoMesa* novo = malloc(sizeof(NoMesa));
    if (novo == NULL) {
        return 0;
    }
    novo->dado = p;
    novo->ant = NULL;
    novo->prox = *m;

    if (*m != NULL) {
        (*m)->ant = novo;
    }
    *m = novo;
    return 1;
}

int joga_na_direita(Mesa* m, Pedra p) {
    if (m == NULL) {
        return 0;
    }

    NoMesa* ultimo = *m;
    if (ultimo != NULL) {
        while (ultimo->prox != NULL) {
            ultimo = ultimo->prox;
        }
        int ponta = ultimo->dado.lado2;
        if (p.lado2 == ponta) {
            vira_pedra(&p);
        } else if (p.lado1 != ponta) {
            return 0;
        }
    }

    NoMesa* novo = malloc(sizeof(NoMesa));
    if (novo == NULL) {
        return 0;
    }
    novo->dado = p;
    novo->prox = NULL;

    if (*m == NULL) {
        novo->ant = NULL;
        *m = novo;
    } else {
        ultimo->prox = novo;
        novo->ant = ultimo;
    }
    return 1;
}

int ponta_esquerda(Mesa* m) {
    if (m == NULL || *m == NULL) {
        return -1;
    }
    return (*m)->dado.lado1;
}

int ponta_direita(Mesa* m) {
    if (m == NULL || *m == NULL) {
        return -1;
    }
    NoMesa* atual = *m;
    while (atual->prox != NULL) {
        atual = atual->prox;
    }
    return atual->dado.lado2;
}

void imprime_mesa(Mesa* m) {
    if (m == NULL || *m == NULL) {
        printf("(Mesa vazia)\n");
        return;
    }

    NoMesa* atual = *m;
    while (atual != NULL) {
        printf("[%d|%d] ", atual->dado.lado1, atual->dado.lado2);
        atual = atual->prox;
    }
    printf("\n");
}

void libera_mesa(Mesa* m) {
    if (m == NULL) {
        return;
    }

    while (*m != NULL) {
        NoMesa* temp = *m;
        *m = (*m)->prox;
        free(temp);
    }
    free(m);
}

void imprime_contagem_mesa(Mesa* m) {
    if (m == NULL || *m == NULL) {
        printf("A mesa está vazia.\n");
        return;
    }
    int contagem[7] = {0};
    NoMesa* atual = *m;
    while (atual != NULL) {
        contagem[atual->dado.lado1]++;
        if (atual->dado.lado2 != atual->dado.lado1)
            contagem[atual->dado.lado2]++;
        atual = atual->prox;
    }
    printf("\n--- CONTAGEM DE NÚMEROS NA MESA ---\n");
    for (int i = 0; i <= 6; i++) {
        if (contagem[i] == 7)
            printf("Número %d: %d/7 (FECHADO)\n", i, contagem[i]);
        else
            printf("Número %d: %d/7\n", i, contagem[i]);
    }
}
