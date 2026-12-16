#include "includes/Mesa.h"

Mesa* cria_mesa(){
    Mesa* lista = malloc(sizeof(Mesa));
    if (lista != NULL) *lista = NULL;
    return lista;
}

int joga_na_esquerda(Mesa* m, Pedra p){
    if (!m) return 0;

    if(*m != NULL){
        int ponta = (*m)->dado.lado1;
        int temp;

        if(p.lado1 == ponta){
            temp = p.lado1;
            p.lado1 = p.lado2;
            p.lado2 = temp;

        }else if(p.lado2 != ponta){
            return 0;
        }
    }

    NoMesa* novo = malloc(sizeof(NoMesa));
    if (!novo) return 0;

    novo->dado = p;
    novo->ant = NULL;
    novo->prox = *m;

    if (*m != NULL){
        (*m)->ant = novo;
    }
    *m = novo;

    return 1;
}

int joga_na_direita(Mesa* m, Pedra p) {
    if (!m) return 0;

    NoMesa* atual = *m;

    if (atual != NULL) {
        while (atual->prox != NULL) {
            atual = atual->prox;
        }

        int ponta = atual->dado.lado2;
        int temp;

        if (p.lado2 == ponta) {
            temp = p.lado1;
            p.lado1 = p.lado2;
            p.lado2 = temp;

        } else if (p.lado1 != ponta) {
            return 0;
        }
    }

    NoMesa* novo = malloc(sizeof(NoMesa));
    if (!novo) return 0;

    novo->dado = p;
    novo->prox = NULL;

    if (*m == NULL) {
        novo->ant = NULL;
        *m = novo;
    } else {
        atual->prox = novo;
        novo->ant = atual;
    }

    return 1;
}

int ponta_esquerda(Mesa* m){
    if(!m || !*m) return -1;
    
    return (*m)->dado.lado1;
}

int ponta_direita(Mesa* m){
    if(!m || !*m) return -1;

    NoMesa* atual = *m;
    while(atual->prox != NULL){
        atual = atual->prox;
    }

    return atual->dado.lado2;
}

void imprime_mesa(Mesa* m){
    if (!m || !*m) return;

    NoMesa* atual = *m;
    while (atual != NULL) {
        printf("[%d|%d]\t", atual->dado.lado1, atual->dado.lado2);
        atual = atual->prox;
    }
    printf("\n");
}

void imprime_contagem_mesa(Mesa* m) {
    if (!m || !*m) {
        printf("A mesa esta vazia.\n");
        return;
    }

    const char* nomes[7] = {"Branca", "As", "Duque", "Terno", "Quadra", "Quina", "Sena"};
    int contagem[7] = {0};
    NoMesa* atual = *m;

    while (atual != NULL) {
        contagem[atual->dado.lado1]++;
        if (atual->dado.lado2 != atual->dado.lado1) {
            contagem[atual->dado.lado2]++;
        }
        atual = atual->prox;
    }

    printf("=== CONTAGEM DE PEDRAS NA MESA ===\n");
    for (int i = 0; i < 7; i++) {
        printf("%s (%d): %d/7", nomes[i], i, contagem[i]);
        if (contagem[i] == 7) {
            printf(" (FECHADO)");
        }
        printf("\n");
    }
}

void libera_mesa(Mesa* m) {
    if (!m) return;

    NoMesa* atual;
    while (*m != NULL) {
        atual = *m;
        *m = (*m)->prox;
        free(atual);
    }
    free(m);
}
