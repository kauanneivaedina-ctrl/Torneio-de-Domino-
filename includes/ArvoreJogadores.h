#ifndef ARVOREJOGADORES_H
#define ARVOREJOGADORES_H

#include "Domino.h"

//No da arvore de jogadores.
typedef struct No{
    Jogador dado;
    No* direita, *esquerda;
}No;

typedef No* ArvJogador; 

ArvJogador* cria_cadastro_jogadores();
int insere_jogador(ArvJogador* raiz, Jogador j);
void imprime_jogadores_em_ordem(ArvJogador* raiz);
Jogador* consulta_jogador(ArvJogador* raiz, int codigo);

#endif