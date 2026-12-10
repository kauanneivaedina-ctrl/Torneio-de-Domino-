#include "includes/ArvoreJogadores.h"

ArvJogador* cria_cadastro_jogadores(){
    ArvJogador* arv = malloc(sizeof(ArvJogador));
    if(arv != NULL) *arv = NULL;
    return arv;
}

int insere_jogador(ArvJogador* raiz, Jogador j){
    if(!raiz) return 0;

    NoArvore* novo;
    novo = malloc(sizeof(NoArvore));
    if(!novo) return 0;

    novo->dado = j;
    novo->direita = NULL;
    novo->esquerda = NULL;

    if(*raiz == NULL)
        *raiz = novo;
    else{
        NoArvore* atual = *raiz;
        NoArvore* ant = NULL;

        while(atual != NULL){
            ant = atual;
            if(j.codigo == atual->dado.codigo){
                free(novo);
                return 0;
            }

            if(j.codigo > atual->dado.codigo)
                atual = atual->direita;
            else
                atual = atual->esquerda;
        }

        if(j.codigo > ant->dado.codigo){
            ant->direita = novo;
        }else{
            ant->esquerda = novo;
        }

    }

    return 1;
}

void imprime_jogadores_em_ordem(ArvJogador* raiz){
    if(!raiz) return;

    if(*raiz != NULL){
        imprime_jogadores_em_ordem(&((*raiz)->esquerda));
        printf("Codigo: %d\n",(*raiz)->dado.codigo);
        printf("Nome: %s\n",(*raiz)->dado.nome);
        printf("Partidas jogadas: %d\n",(*raiz)->dado.partidas);
        printf("Total de pontos: %d\n",(*raiz)->dado.pontos);
        printf("Total de vitrorias: %d\n",(*raiz)->dado.vitorias);
        printf("==============================\n\n");
        imprime_jogadores_em_ordem(&((*raiz)->direita));
    }
}

Jogador* consulta_jogador(ArvJogador* raiz, int codigo){
    if(!raiz) return 0;

    NoArvore* atual = *raiz;
    while(atual != NULL){
        if(codigo == atual->dado.codigo){
            return &atual->dado;
        }

        if(codigo > atual->dado.codigo)
            atual = atual->direita;
        else
            atual = atual->esquerda;
    }
    return NULL;
}