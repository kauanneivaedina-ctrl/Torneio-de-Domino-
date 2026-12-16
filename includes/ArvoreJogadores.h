#ifndef ARVOREJOGADORES_H
#define ARVOREJOGADORES_H

#include "Domino.h"

typedef struct NoArvore {
    Jogador dado;
    struct NoArvore* esq;
    struct NoArvore* dir;
} NoArvore;

typedef NoArvore* ArvJogador;

ArvJogador* cria_cadastro_jogadores();
int insere_jogador(ArvJogador* raiz, Jogador j);
Jogador* consulta_jogador(ArvJogador* raiz, int codigo);
void imprime_jogadores_em_ordem(ArvJogador* raiz);
Lista* gera_classificacao(ArvJogador* raiz);
int total_jogadores(ArvJogador* raiz);
void imprime_classificacao(Lista* lista);
void libera_lista_classificacao(Lista* lista);
void libera_cadastro_jogadores(ArvJogador* raiz);

#endif
