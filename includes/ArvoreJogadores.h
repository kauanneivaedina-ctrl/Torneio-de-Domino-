#ifndef ARVOREJOGADORES_H
#define ARVOREJOGADORES_H

#include "Domino.h"

// Nó da árvore de jogadores
typedef struct NoArvore{
    Jogador dado;
    struct NoArvore* direita, *esquerda;
}NoArvore;

typedef NoArvore* ArvJogador; 

ArvJogador* cria_cadastro_jogadores();
int insere_jogador(ArvJogador* raiz, Jogador j);
void imprime_jogador(Jogador j);
void imprime_jogadores_em_ordem(ArvJogador* raiz);
Jogador* consulta_jogador(ArvJogador* raiz, int codigo);
Lista* gera_classificacao(ArvJogador* raiz);
int total_jogadores(ArvJogador* raiz);
void imprime_classificacao(Lista* li);
void libera_lista_classificacao(Lista* li);
void libera_cadastro_jogadores(ArvJogador* raiz);

#endif