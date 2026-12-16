#include "../includes/ArvoreJogadores.h"

ArvJogador* cria_cadastro_jogadores() {
    ArvJogador* arv = malloc(sizeof(ArvJogador));
    if (arv != NULL) {
        *arv = NULL;
    }
    return arv;
}

int insere_jogador(ArvJogador* raiz, Jogador j) {
    if (raiz == NULL) {
        return 0;
    }

    NoArvore* novo = malloc(sizeof(NoArvore));
    if (novo == NULL) {
        return 0;
    }
    novo->dado = j;
    novo->esq = NULL;
    novo->dir = NULL;

    if (*raiz == NULL) {
        *raiz = novo;
        return 1;
    }

    NoArvore* atual = *raiz;
    NoArvore* pai = NULL;
    while (atual != NULL) {
        pai = atual;
        if (j.codigo == atual->dado.codigo) {
            free(novo);
            return 0;
        }
        if (j.codigo < atual->dado.codigo) {
            atual = atual->esq;
        } else {
            atual = atual->dir;
        }
    }

    if (j.codigo < pai->dado.codigo) {
        pai->esq = novo;
    } else {
        pai->dir = novo;
    }
    return 1;
}

Jogador* consulta_jogador(ArvJogador* raiz, int codigo) {
    if (raiz == NULL) {
        return NULL;
    }

    NoArvore* atual = *raiz;
    while (atual != NULL) {
        if (codigo == atual->dado.codigo) {
            return &atual->dado;
        }
        if (codigo < atual->dado.codigo) {
            atual = atual->esq;
        } else {
            atual = atual->dir;
        }
    }
    return NULL;
}

static void em_ordem(NoArvore* no) {
    if (no == NULL) {
        return;
    }
    em_ordem(no->esq);
    printf("Cód: %d | Nome: %s | Partidas: %d | Vitórias: %d | Pontos: %d\n",
           no->dado.codigo, no->dado.nome, no->dado.partidas,
           no->dado.vitorias, no->dado.pontos);
    em_ordem(no->dir);
}

void imprime_jogadores_em_ordem(ArvJogador* raiz) {
    if (raiz == NULL || *raiz == NULL) {
        printf("Nenhum jogador cadastrado.\n");
        return;
    }
    em_ordem(*raiz);
}

static int vem_antes(Jogador a, Jogador b) {
    if (a.vitorias != b.vitorias) {
        return a.vitorias > b.vitorias;
    }
    if (a.pontos != b.pontos) {
        return a.pontos > b.pontos;
    }
    return a.codigo < b.codigo;
}

static void insere_ordenado(Lista* lista, Jogador j) {
    NoLista* novo = malloc(sizeof(NoLista));
    if (novo == NULL) {
        return;
    }
    novo->dado = j;
    novo->prox = NULL;

    if (*lista == NULL || vem_antes(j, (*lista)->dado)) {
        novo->prox = *lista;
        *lista = novo;
        return;
    }

    NoLista* atual = *lista;
    while (atual->prox != NULL && !vem_antes(j, atual->prox->dado)) {
        atual = atual->prox;
    }
    novo->prox = atual->prox;
    atual->prox = novo;
}

static void preenche_lista(NoArvore* no, Lista* lista) {
    if (no == NULL) {
        return;
    }
    preenche_lista(no->esq, lista);
    insere_ordenado(lista, no->dado);
    preenche_lista(no->dir, lista);
}

Lista* gera_classificacao(ArvJogador* raiz) {
    Lista* lista = malloc(sizeof(Lista));
    if (lista == NULL) {
        return NULL;
    }
    *lista = NULL;
    if (raiz != NULL && *raiz != NULL) {
        preenche_lista(*raiz, lista);
    }
    return lista;
}

static int contar_nos(NoArvore* no) {
    if (no == NULL) {
        return 0;
    }
    return 1 + contar_nos(no->esq) + contar_nos(no->dir);
}

int total_jogadores(ArvJogador* raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return contar_nos(*raiz);
}

void imprime_classificacao(Lista* lista) {
    if (lista == NULL || *lista == NULL) {
        printf("Nenhum jogador cadastrado.\n");
        return;
    }

    printf("\n=== CLASSIFICAÇÃO DO TORNEIO ===\n");
    NoLista* atual = *lista;
    int pos = 1;
    while (atual != NULL) {
        printf("%dº - %s (Cód. %d) | Vitórias: %d | Pontos: %d | Partidas: %d\n",
               pos, atual->dado.nome, atual->dado.codigo,
               atual->dado.vitorias, atual->dado.pontos, atual->dado.partidas);
        pos++;
        atual = atual->prox;
    }
}

void libera_lista_classificacao(Lista* lista) {
    if (lista == NULL) {
        return;
    }
    while (*lista != NULL) {
        NoLista* temp = *lista;
        *lista = (*lista)->prox;
        free(temp);
    }
    free(lista);
}

static void libera_nos(NoArvore* no) {
    if (no == NULL) {
        return;
    }
    libera_nos(no->esq);
    libera_nos(no->dir);
    free(no);
}

void libera_cadastro_jogadores(ArvJogador* raiz) {
    if (raiz == NULL) {
        return;
    }
    libera_nos(*raiz);
    free(raiz);
}
