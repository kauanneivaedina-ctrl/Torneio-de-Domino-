#include "../includes/RodaJogadores.h"

Roda* cria_roda() {
    Roda* nova_roda = malloc(sizeof(Roda));
    if (nova_roda != NULL) {
        *nova_roda = NULL;
    }
    return nova_roda;
}

int insere_na_roda(Roda* roda, int codigo_jogador) {
    if (roda == NULL) {
        return 0;
    }

    int quantidade_na_roda = 0;
    NoRoda* ultimo_no = NULL;

    if (*roda != NULL) {
        NoRoda* no_atual = *roda;
        do {
            if (no_atual->codigo == codigo_jogador) {
                return 0;
            }
            ultimo_no = no_atual;
            quantidade_na_roda++;
            no_atual = no_atual->prox;
        } while (no_atual != *roda);
    }

    if (quantidade_na_roda >= 4) {
        return 0;
    }

    NoRoda* novo_no = malloc(sizeof(NoRoda));
    if (novo_no == NULL) {
        return 0;
    }

    novo_no->codigo = codigo_jogador;
    novo_no->indiceMao = quantidade_na_roda;

    if (*roda == NULL) {
        *roda = novo_no;
        novo_no->prox = novo_no;
    } else {
        ultimo_no->prox = novo_no;
        novo_no->prox = *roda;
    }

    return 1;
}

int jogador_da_vez(Roda* roda) {
    if (roda == NULL || *roda == NULL) {
        return -1;
    }

    return (*roda)->codigo;
}

int passa_vez(Roda* roda) {
    if (roda == NULL || *roda == NULL) {
        return 0;
    }

    *roda = (*roda)->prox;
    return 1;
}

int indice_jogador_da_vez(Roda* roda) {
    if (roda == NULL || *roda == NULL) {
        return -1;
    }

    return (*roda)->indiceMao;
}

int tamanho_roda(Roda* roda) {
    if (roda == NULL || *roda == NULL) {
        return 0;
    }

    int quantidade = 0;
    NoRoda* no_atual = *roda;
    do {
        quantidade++;
        no_atual = no_atual->prox;
    } while (no_atual != *roda);

    return quantidade;
}

void libera_roda(Roda* roda) {
    if (roda == NULL) {
        return;
    }

    if (*roda != NULL) {
        NoRoda* primeiro_no = *roda;
        NoRoda* no_atual = primeiro_no->prox;
        while (no_atual != primeiro_no) {
            NoRoda* proximo_no = no_atual->prox;
            free(no_atual);
            no_atual = proximo_no;
        }
        free(primeiro_no);
        *roda = NULL;
    }
    free(roda);
}
