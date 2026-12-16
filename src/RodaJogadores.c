#include "../includes/RodaJogadores.h"

Roda* cria_roda(){
    Roda* lista = malloc(sizeof(Roda));
    if (lista != NULL) *lista = NULL;
    return lista;
}

int insere_na_roda(Roda* r, int codigoJogador){
    if(!r) return 0;

    int qtd = 0;
    NoRoda* ultimo = NULL;
    if(*r != NULL){
        NoRoda* atual = *r;
        do {
            if(atual->codigo == codigoJogador){
                return 0; // Retorna 0 se o jogador já estiver na roda
            }
            ultimo = atual;
            qtd++;
            atual = atual->prox;
        } while(atual != *r);
    }

    if (qtd >= 4) return 0; // Máximo de 4 jogadores na roda

    NoRoda *novo = malloc(sizeof(NoRoda));
    if(!novo) return 0;

    novo->codigo = codigoJogador;
    novo->indiceMao = qtd;
    if((*r) == NULL){
        *r = novo;
        novo->prox = novo;
    }else{
        ultimo->prox = novo;
        novo->prox = *r;
    }
    return 1;
}

int jogador_da_vez(Roda* r){
    if(!r || !*r) return -1;

    return (*r)->codigo;
}

int passa_vez(Roda* r){
    if(!r || !*r) return 0;

    *r = (*r)->prox;
    return 1;
}

int indice_jogador_da_vez(Roda* r) {
    if (!r || !*r) return -1;

    return (*r)->indiceMao;
}

int tamanho_roda(Roda* r) {
    if (!r || !*r) return 0;

    int count = 0;
    NoRoda* atual = *r;
    do {
        count++;
        atual = atual->prox;
    } while (atual != *r);

    return count;
}

void libera_roda(Roda* r) {
    if (!r) return;

    if (*r != NULL) {
        NoRoda* inicio = *r;
        NoRoda* atual = inicio->prox;
        while (atual != inicio) {
            NoRoda* prox = atual->prox;
            free(atual);
            atual = prox;
        }
        free(inicio);
        *r = NULL;
    }
    free(r);
}