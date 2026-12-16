#ifndef DOMINO_H
#define DOMINO_H

#include <stdio.h>
#include <stdlib.h>

#define TOTAL_PEDRAS 28

typedef struct {
    int lado1;
    int lado2;
} Pedra;

typedef struct {
    int codigo;
    char nome[40];
    int partidas;
    int vitorias;
    int pontos;
} Jogador;

typedef struct NoLista{
    Jogador dado;
    struct NoLista* prox;
}NoLista;

typedef NoLista* Lista;

static inline void limpar_buffer(void) {
    int caractere = getchar();
    while (caractere != '\n' && caractere != EOF) {
        caractere = getchar();
    }
}

#endif