#include "../includes/RodaJogadores.h"

Roda* cria_roda() {
    Roda* r = malloc(sizeof(Roda));
    if (r != NULL) {
        *r = NULL;
    }
    return r;
}

int insere_na_roda(Roda* r, int codigoJogador) {
    if (r == NULL) {
        return 0;
    }

    int qtd = 0;
    NoRoda* ultimo = NULL;
    if (*r != NULL) {
        NoRoda* atual = *r;
        do {
            if (atual->codigo == codigoJogador) {
                return 0;
            }
            ultimo = atual;
            qtd++;
            atual = atual->prox;
        } while (atual != *r);
    }

    if (qtd >= 4) {
        return 0;
    }

    NoRoda* novo = malloc(sizeof(NoRoda));
    if (novo == NULL) {
        return 0;
    }
    novo->codigo = codigoJogador;
    novo->indiceMao = qtd;

    if (*r == NULL) {
        *r = novo;
        novo->prox = novo;
    } else {
        ultimo->prox = novo;
        novo->prox = *r;
    }
    return 1;
}

int jogador_da_vez(Roda* r) {
    if (r == NULL || *r == NULL) {
        return -1;
    }
    return (*r)->codigo;
}

int passa_vez(Roda* r) {
    if (r == NULL || *r == NULL) {
        return 0;
    }
    *r = (*r)->prox;
    return 1;
}

void libera_roda(Roda* r) {
    if (r == NULL) {
        return;
    }

    if (*r != NULL) {
        NoRoda* primeiro = *r;
        NoRoda* atual = primeiro->prox;
        while (atual != primeiro) {
            NoRoda* prox = atual->prox;
            free(atual);
            atual = prox;
        }
        free(primeiro);
        *r = NULL;
    }
    free(r);
}
