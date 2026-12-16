#include "../includes/ArvoreJogadores.h"

ArvJogador* cria_cadastro_jogadores() {
    ArvJogador* nova_arvore = malloc(sizeof(ArvJogador));
    if (nova_arvore != NULL) {
        *nova_arvore = NULL;
    }
    return nova_arvore;
}

int insere_jogador(ArvJogador* raiz, Jogador jogador) {
    if (raiz == NULL) {
        return 0;
    }

    NoArvore* novo_no = malloc(sizeof(NoArvore));
    if (novo_no == NULL) {
        return 0;
    }

    novo_no->dado = jogador;
    novo_no->direita = NULL;
    novo_no->esquerda = NULL;

    if (*raiz == NULL) {
        *raiz = novo_no;
        return 1;
    }

    NoArvore* no_atual = *raiz;
    NoArvore* no_pai = NULL;

    while (no_atual != NULL) {
        no_pai = no_atual;
        if (jogador.codigo == no_atual->dado.codigo) {
            free(novo_no);
            return 0;
        }

        if (jogador.codigo > no_atual->dado.codigo) {
            no_atual = no_atual->direita;
        } else {
            no_atual = no_atual->esquerda;
        }
    }

    if (jogador.codigo > no_pai->dado.codigo) {
        no_pai->direita = novo_no;
    } else {
        no_pai->esquerda = novo_no;
    }

    return 1;
}

void imprime_jogador(Jogador jogador) {
    printf("Código: %d\n", jogador.codigo);
    printf("Nome: %s\n", jogador.nome);
    printf("Partidas jogadas: %d\n", jogador.partidas);
    printf("Total de pontos: %d\n", jogador.pontos);
    printf("Total de vitórias: %d\n", jogador.vitorias);
    printf("==============================\n\n");
}

static void imprime_nos_em_ordem(NoArvore* no_atual) {
    if (no_atual == NULL) {
        return;
    }

    imprime_nos_em_ordem(no_atual->esquerda);
    imprime_jogador(no_atual->dado);
    imprime_nos_em_ordem(no_atual->direita);
}

void imprime_jogadores_em_ordem(ArvJogador* raiz) {
    if (raiz == NULL) {
        return;
    }

    imprime_nos_em_ordem(*raiz);
}

Jogador* consulta_jogador(ArvJogador* raiz, int codigo) {
    if (raiz == NULL) {
        return NULL;
    }

    NoArvore* no_atual = *raiz;
    while (no_atual != NULL) {
        if (codigo == no_atual->dado.codigo) {
            return &no_atual->dado;
        }

        if (codigo > no_atual->dado.codigo) {
            no_atual = no_atual->direita;
        } else {
            no_atual = no_atual->esquerda;
        }
    }
    return NULL;
}

static int deve_vir_antes(Jogador primeiro, Jogador segundo) {
    if (primeiro.vitorias != segundo.vitorias) {
        return primeiro.vitorias > segundo.vitorias;
    }
    if (primeiro.pontos != segundo.pontos) {
        return primeiro.pontos > segundo.pontos;
    }
    return primeiro.codigo < segundo.codigo;
}

static void insere_ordenado_classificacao(Lista* lista, Jogador jogador) {
    if (lista == NULL) {
        return;
    }

    NoLista* novo_no = malloc(sizeof(NoLista));
    if (novo_no == NULL) {
        return;
    }

    novo_no->dado = jogador;
    novo_no->prox = NULL;

    if (*lista == NULL || deve_vir_antes(jogador, (*lista)->dado)) {
        novo_no->prox = *lista;
        *lista = novo_no;
        return;
    }

    NoLista* no_atual = *lista;
    while (no_atual->prox != NULL && !deve_vir_antes(jogador, no_atual->prox->dado)) {
        no_atual = no_atual->prox;
    }
    novo_no->prox = no_atual->prox;
    no_atual->prox = novo_no;
}

static void preenche_classificacao(NoArvore* no_atual, Lista* lista) {
    if (no_atual == NULL) {
        return;
    }

    preenche_classificacao(no_atual->esquerda, lista);
    insere_ordenado_classificacao(lista, no_atual->dado);
    preenche_classificacao(no_atual->direita, lista);
}

Lista* gera_classificacao(ArvJogador* raiz) {
    Lista* lista = malloc(sizeof(Lista));
    if (lista == NULL) {
        return NULL;
    }
    *lista = NULL;

    if (raiz != NULL && *raiz != NULL) {
        preenche_classificacao(*raiz, lista);
    }

    return lista;
}

static int contar_nos_arvore(NoArvore* no_atual) {
    if (no_atual == NULL) {
        return 0;
    }

    int total_esquerda = contar_nos_arvore(no_atual->esquerda);
    int total_direita = contar_nos_arvore(no_atual->direita);
    return 1 + total_esquerda + total_direita;
}

int total_jogadores(ArvJogador* raiz) {
    if (raiz == NULL) {
        return 0;
    }

    return contar_nos_arvore(*raiz);
}

void imprime_classificacao(Lista* lista) {
    if (lista == NULL || *lista == NULL) {
        printf("Nenhum jogador cadastrado para classificação.\n");
        return;
    }

    printf("\n=== CLASSIFICAÇÃO DO TORNEIO ===\n");
    NoLista* no_atual = *lista;
    int posicao_ranking = 1;

    while (no_atual != NULL) {
        printf("%dº - %s (Cód. %d) | Vitórias: %d | Pontos: %d | Partidas: %d\n",
               posicao_ranking,
               no_atual->dado.nome,
               no_atual->dado.codigo,
               no_atual->dado.vitorias,
               no_atual->dado.pontos,
               no_atual->dado.partidas);
        posicao_ranking++;
        no_atual = no_atual->prox;
    }
    printf("================================\n");
}

void libera_lista_classificacao(Lista* lista) {
    if (lista == NULL) {
        return;
    }

    NoLista* no_para_liberar;
    while (*lista != NULL) {
        no_para_liberar = *lista;
        *lista = (*lista)->prox;
        free(no_para_liberar);
    }
    free(lista);
}

static void libera_nos_arvore(NoArvore* no_atual) {
    if (no_atual == NULL) {
        return;
    }

    libera_nos_arvore(no_atual->esquerda);
    libera_nos_arvore(no_atual->direita);
    free(no_atual);
}

void libera_cadastro_jogadores(ArvJogador* raiz) {
    if (raiz == NULL) {
        return;
    }

    libera_nos_arvore(*raiz);
    free(raiz);
}

typedef struct {
    int total_jogadores;
    int jogadores_ativos;
    int total_vitorias;
    int total_pontos;
    int encontrou_ativo;
    Jogador lider_aproveitamento;
    double maior_aproveitamento;
    Jogador maior_pontuador;
} ResumoTorneio;

static int tem_melhor_aproveitamento(Jogador candidato, double aproveitamento_candidato, ResumoTorneio* resumo) {
    if (aproveitamento_candidato != resumo->maior_aproveitamento) {
        return aproveitamento_candidato > resumo->maior_aproveitamento;
    }
    if (candidato.vitorias != resumo->lider_aproveitamento.vitorias) {
        return candidato.vitorias > resumo->lider_aproveitamento.vitorias;
    }
    if (candidato.pontos != resumo->lider_aproveitamento.pontos) {
        return candidato.pontos > resumo->lider_aproveitamento.pontos;
    }
    return candidato.codigo < resumo->lider_aproveitamento.codigo;
}

static int tem_mais_pontos(Jogador candidato, ResumoTorneio* resumo) {
    if (candidato.pontos != resumo->maior_pontuador.pontos) {
        return candidato.pontos > resumo->maior_pontuador.pontos;
    }
    if (candidato.vitorias != resumo->maior_pontuador.vitorias) {
        return candidato.vitorias > resumo->maior_pontuador.vitorias;
    }
    return candidato.codigo < resumo->maior_pontuador.codigo;
}

static void coletar_estatisticas_arvore(NoArvore* no_atual, ResumoTorneio* resumo) {
    if (no_atual == NULL) {
        return;
    }

    coletar_estatisticas_arvore(no_atual->esquerda, resumo);

    Jogador jogador = no_atual->dado;
    resumo->total_jogadores++;
    resumo->total_vitorias += jogador.vitorias;
    resumo->total_pontos += jogador.pontos;

    if (jogador.partidas > 0) {
        resumo->jogadores_ativos++;
        double aproveitamento = ((double)jogador.vitorias * 100.0) / (double)jogador.partidas;

        if (!resumo->encontrou_ativo) {
            resumo->encontrou_ativo = 1;
            resumo->lider_aproveitamento = jogador;
            resumo->maior_aproveitamento = aproveitamento;
            resumo->maior_pontuador = jogador;
        } else {
            if (tem_melhor_aproveitamento(jogador, aproveitamento, resumo)) {
                resumo->lider_aproveitamento = jogador;
                resumo->maior_aproveitamento = aproveitamento;
            }
            if (tem_mais_pontos(jogador, resumo)) {
                resumo->maior_pontuador = jogador;
            }
        }
    }

    coletar_estatisticas_arvore(no_atual->direita, resumo);
}

void imprime_estatisticas_torneio(ArvJogador* raiz) {
    if (raiz == NULL || *raiz == NULL) {
        printf("Nenhum jogador cadastrado para exibir estatísticas.\n");
        return;
    }

    ResumoTorneio resumo;
    resumo.total_jogadores = 0;
    resumo.jogadores_ativos = 0;
    resumo.total_vitorias = 0;
    resumo.total_pontos = 0;
    resumo.encontrou_ativo = 0;
    resumo.maior_aproveitamento = 0.0;

    coletar_estatisticas_arvore(*raiz, &resumo);

    double media_pontos_por_jogador = (double)resumo.total_pontos / (double)resumo.total_jogadores;
    double media_pontos_por_partida = 0.0;
    if (resumo.total_vitorias > 0) {
        media_pontos_por_partida = (double)resumo.total_pontos / (double)resumo.total_vitorias;
    }

    printf("\n=== ESTATÍSTICAS GERAIS DO TORNEIO ===\n");
    printf("Total de jogadores cadastrados: %d (ativos: %d)\n",
           resumo.total_jogadores, resumo.jogadores_ativos);
    printf("Total de partidas realizadas: %d\n", resumo.total_vitorias);
    printf("Total de pontos acumulados: %d\n", resumo.total_pontos);
    printf("Média de pontos por jogador: %.2f\n", media_pontos_por_jogador);
    printf("Média de pontos por partida: %.2f\n", media_pontos_por_partida);

    if (resumo.encontrou_ativo) {
        printf("Melhor aproveitamento: %s (Cód. %d) - %.1f%% (%d/%d vitórias, %d pts)\n",
               resumo.lider_aproveitamento.nome,
               resumo.lider_aproveitamento.codigo,
               resumo.maior_aproveitamento,
               resumo.lider_aproveitamento.vitorias,
               resumo.lider_aproveitamento.partidas,
               resumo.lider_aproveitamento.pontos);
        printf("Maior pontuador: %s (Cód. %d) - %d pts\n",
               resumo.maior_pontuador.nome,
               resumo.maior_pontuador.codigo,
               resumo.maior_pontuador.pontos);
    } else {
        printf("Nenhuma partida foi disputada até o momento.\n");
    }
    printf("======================================\n");
}
