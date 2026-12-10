#include "includes/RodaJogadores.h"

Roda* cria_roda(){
    Roda* lista = malloc(sizeof(Roda));
    if (lista != NULL) *lista = NULL;
    return lista;
}

int insere_na_roda(Roda* r, int codigoJogador){
    if(!r) return 0;

    No *novo = malloc(sizeof(No));
    if(novo == NULL) return 0;

    novo->dado.codigo = codigoJogador; 
    if((*r) == NULL){
        *r = novo;
        novo->prox = novo;
    }else{
        No *aux = *r;
        while(aux->prox != (*r)){
            aux = aux->prox;
        }
        aux->prox = novo;
        novo->prox = *r;
    }
    return 1;
}