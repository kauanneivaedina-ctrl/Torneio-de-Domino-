#include "../includes/ArvoreJogadores.h"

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

void imprime_jogador(Jogador j){
    printf("Código: %d\n", j.codigo);
    printf("Nome: %s\n", j.nome);
    printf("Partidas jogadas: %d\n", j.partidas);
    printf("Total de pontos: %d\n", j.pontos);
    printf("Total de vitórias: %d\n", j.vitorias);
    printf("==============================\n\n");
}

void imprime_jogadores_em_ordem(ArvJogador* raiz){
    if(!raiz) return;

    if(*raiz != NULL){
        imprime_jogadores_em_ordem(&((*raiz)->esquerda));
        imprime_jogador((*raiz)->dado);
        imprime_jogadores_em_ordem(&((*raiz)->direita));
    }
}

Jogador* consulta_jogador(ArvJogador* raiz, int codigo){
    if(!raiz) return NULL;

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

static int deve_vir_antes(Jogador a, Jogador b) {
    if (a.vitorias != b.vitorias) {
        return a.vitorias > b.vitorias;
    }
    if (a.pontos != b.pontos) {
        return a.pontos > b.pontos;
    }
    return a.codigo < b.codigo;
}

static void insere_ordenado_classificacao(Lista* li, Jogador j) {
    if (!li) return;

    NoLista* novo = malloc(sizeof(NoLista));
    if (!novo) return;

    novo->dado = j;
    novo->prox = NULL;

    if (*li == NULL || deve_vir_antes(j, (*li)->dado)) {
        novo->prox = *li;
        *li = novo;
        return;
    }

    NoLista* atual = *li;
    while (atual->prox != NULL && !deve_vir_antes(j, atual->prox->dado)) {
        atual = atual->prox;
    }
    novo->prox = atual->prox;
    atual->prox = novo;
}

static void preenche_classificacao(NoArvore* no, Lista* li) {
    if (no == NULL) return;

    preenche_classificacao(no->esquerda, li);
    insere_ordenado_classificacao(li, no->dado);
    preenche_classificacao(no->direita, li);
}

Lista* gera_classificacao(ArvJogador* raiz) {
    Lista* li = malloc(sizeof(Lista));
    if (!li) return NULL;
    *li = NULL;

    if (raiz != NULL && *raiz != NULL) {
        preenche_classificacao(*raiz, li);
    }

    return li;
}

int total_jogadores(ArvJogador* raiz) {
    if (!raiz || *raiz == NULL) return 0;

    return 1 + total_jogadores(&((*raiz)->esquerda)) + total_jogadores(&((*raiz)->direita));
}

void imprime_classificacao(Lista* li) {
    if (!li || *li == NULL) {
        printf("Nenhum jogador cadastrado para classificação.\n");
        return;
    }

    printf("\n=== CLASSIFICAÇÃO DO TORNEIO ===\n");
    NoLista* atual = *li;
    int pos = 1;
    while (atual != NULL) {
        printf("%dº - %s (Cód. %d) | Vitórias: %d | Pontos: %d | Partidas: %d\n",
               pos, atual->dado.nome, atual->dado.codigo,
               atual->dado.vitorias, atual->dado.pontos, atual->dado.partidas);
        pos++;
        atual = atual->prox;
    }
    printf("================================\n");
}

void libera_lista_classificacao(Lista* li) {
    if (!li) return;

    NoLista* atual;
    while (*li != NULL) {
        atual = *li;
        *li = (*li)->prox;
        free(atual);
    }
    free(li);
}

static void libera_nos_arvore(NoArvore* no) {
    if (no == NULL) return;
    libera_nos_arvore(no->esquerda);
    libera_nos_arvore(no->direita);
    free(no);
}

void libera_cadastro_jogadores(ArvJogador* raiz) {
    if (!raiz) return;
    libera_nos_arvore(*raiz);
    free(raiz);
}

static int deve_vir_antes(Jogador a, Jogador b) {
    if (a.vitorias != b.vitorias) {
        return a.vitorias > b.vitorias;
    }
    if (a.pontos != b.pontos) {
        return a.pontos > b.pontos;
    }
    return a.codigo < b.codigo;
}

static void insere_ordenado_classificacao(Lista* li, Jogador j) {
    if (!li) return;

    NoLista* novo = malloc(sizeof(NoLista));
    if (!novo) return;

    novo->dado = j;
    novo->prox = NULL;

    if (*li == NULL || deve_vir_antes(j, (*li)->dado)) {
        novo->prox = *li;
        *li = novo;
        return;
    }

    NoLista* atual = *li;
    while (atual->prox != NULL && !deve_vir_antes(j, atual->prox->dado)) {
        atual = atual->prox;
    }
    novo->prox = atual->prox;
    atual->prox = novo;
}

static void preenche_classificacao(NoArvore* no, Lista* li) {
    if (no == NULL) return;

    preenche_classificacao(no->esquerda, li);
    insere_ordenado_classificacao(li, no->dado);
    preenche_classificacao(no->direita, li);
}

Lista* gera_classificacao(ArvJogador* raiz) {
    Lista* li = malloc(sizeof(Lista));
    if (!li) return NULL;
    *li = NULL;

    if (raiz != NULL && *raiz != NULL) {
        preenche_classificacao(*raiz, li);
    }

    return li;
}

int total_jogadores(ArvJogador* raiz) {
    if (!raiz || *raiz == NULL) return 0;

    return 1 + total_jogadores(&((*raiz)->esquerda)) + total_jogadores(&((*raiz)->direita));
}

void imprime_classificacao(Lista* li) {
    if (!li || *li == NULL) {
        printf("Nenhum jogador cadastrado para classificação.\n");
        return;
    }

    printf("\n=== CLASSIFICAÇÃO DO TORNEIO ===\n");
    NoLista* atual = *li;
    int pos = 1;
    while (atual != NULL) {
        printf("%dº - %s (Cód. %d) | Vitórias: %d | Pontos: %d | Partidas: %d\n",
               pos, atual->dado.nome, atual->dado.codigo,
               atual->dado.vitorias, atual->dado.pontos, atual->dado.partidas);
        pos++;
        atual = atual->prox;
    }
    printf("================================\n");
}

void libera_lista_classificacao(Lista* li) {
    if (!li) return;

    NoLista* atual;
    while (*li != NULL) {
        atual = *li;
        *li = (*li)->prox;
        free(atual);
    }
    free(li);
}

static void libera_nos_arvore(NoArvore* no) {
    if (no == NULL) return;
    libera_nos_arvore(no->esquerda);
    libera_nos_arvore(no->direita);
    free(no);
}

void libera_cadastro_jogadores(ArvJogador* raiz) {
    if (!raiz) return;
    libera_nos_arvore(*raiz);
    free(raiz);
}

static int melhor_classificado(Jogador a, Jogador b) {
    if (a.vitorias != b.vitorias)
        return a.vitorias > b.vitorias;
    return a.pontos > b.pontos;
}

static int insere_lista_ordenada(Lista* lista, Jogador j) {
    if (lista == NULL) return 0;

    NoLista* novo = malloc(sizeof(NoLista));
    if (novo == NULL) return 0;
    novo->dado = j;

    NoLista* ant = NULL;
    NoLista* atual = *lista;

    while (atual != NULL && melhor_classificado(atual->dado, j)) {
        ant = atual;
        atual = atual->prox;
    }

    if (ant == NULL) {
        novo->prox = *lista;
        *lista = novo;
    } else {
        novo->prox = ant->prox;
        ant->prox = novo;
    }

    return 1;
}

static void preenche_classificacao(ArvJogador* raiz, Lista* classificacao) {
    if (raiz == NULL || *raiz == NULL) return;

    preenche_classificacao(&((*raiz)->esquerda), classificacao);
    insere_lista_ordenada(classificacao, (*raiz)->dado);
    preenche_classificacao(&((*raiz)->direita), classificacao);
}

Lista* gera_classificacao(ArvJogador* raiz) {
    if (raiz == NULL) return NULL;

    Lista* classificacao = malloc(sizeof(Lista));
    if (classificacao == NULL) return NULL;
    *classificacao = NULL;

    preenche_classificacao(raiz, classificacao);

    return classificacao;
}

int conta_jogadores(ArvJogador* raiz){
    if(!raiz || *raiz == NULL) return 0;

    return 1 + conta_jogadores(&((*raiz)->esquerda)) + conta_jogadores(&((*raiz)->direita));
}

static void libera_no_arvore(NoArvore* no){
    if(no == NULL) return;

    libera_no_arvore(no->esquerda);
    libera_no_arvore(no->direita);
    free(no);
}

void libera_arvore(ArvJogador* raiz){
    if(!raiz) return;

    libera_no_arvore(*raiz);
    free(raiz);
}

void libera_lista(Lista* li){
    if(!li) return;

    NoLista* atual;
    while(*li != NULL){
        atual = *li;
        *li = (*li)->prox;
        free(atual);
    }
    free(li);
}


int conta_jogadores(ArvJogador* raiz){
    if(!raiz || *raiz == NULL) return 0;

    return 1 + conta_jogadores(&((*raiz)->esquerda)) + conta_jogadores(&((*raiz)->direita));
}

static void libera_no_arvore(NoArvore* no){
    if(no == NULL) return;

    libera_no_arvore(no->esquerda);
    libera_no_arvore(no->direita);
    free(no);
}

void libera_arvore(ArvJogador* raiz){
    if(!raiz) return;

    libera_no_arvore(*raiz);
    free(raiz);
}

void libera_lista(Lista* li){
    if(!li) return;

    NoLista* atual;
    while(*li != NULL){
        atual = *li;
        *li = (*li)->prox;
        free(atual);
    }
    free(li);
}