#include "includes/RodaJogadores.h"

Roda* cria_roda(){
    Roda* lista = malloc(sizeof(Roda));
    if (lista != NULL) *lista = NULL;
    return lista;
}

int insere_na_roda(Roda* r, int codigoJogador) {
    if (!r) return 0;

    if (*r != NULL) {
        NoRoda* atual = *r;
        do {
            if (atual->dado.codigo == codigoJogador) {
                return 0;
            }
            atual = atual->prox;
        } while (atual != *r);
    }

    NoRoda* novo = malloc(sizeof(NoRoda));
    if (!novo) return 0;

    novo->dado.codigo = codigoJogador;
    if (*r == NULL) {
        *r = novo;
        novo->prox = novo;
    } else {
        NoRoda* aux = *r;
        while (aux->prox != *r) {
            aux = aux->prox;
        }
        aux->prox = novo;
        novo->prox = *r;
    }
    return 1;
}

int jogador_da_vez(Roda* r){
    if(!r || !*r) return -1;

    return (*r)->dado.codigo;
}

int passa_vez(Roda* r){
    if(!r || !*r) return 0;

    *r = (*r)->prox;
    return 1;
}

void libera_roda(Roda* r) {
    if (!r) return;
    if (*r != NULL) {
        NoRoda* atual = (*r)->prox;
        NoRoda* prox;
        while (atual != *r) {
            prox = atual->prox;
            free(atual);
            atual = prox;
        }
        free(*r);
    }
    free(r);
}