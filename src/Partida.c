#include "../includes/Partida.h"

int jogo_fechado(Roda* r, Mao* maos[4], Mesa* m) {
    if (r == NULL || *r == NULL || maos == NULL || m == NULL || *m == NULL) {
        return 0;
    }

    int esq = ponta_esquerda(m);
    int dir = ponta_direita(m);
    Pedra teste;

    for (int i = 0; i < 4; i++) {
        if (maos[i] == NULL || *maos[i] == NULL) {
            return 0;
        }
        if (escolhe_pedra(maos[i], esq, dir, &teste)) {
            return 0;
        }
    }
    return 1;
}

static int tem_duplo_seis(Mao* mao) {
    NoMao* atual = *mao;
    while (atual != NULL) {
        if (atual->dado.lado1 == 6 && atual->dado.lado2 == 6) {
            return 1;
        }
        atual = atual->prox;
    }
    return 0;
}

static int executar_partida(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m, int passo_a_passo) {
    if (r == NULL || *r == NULL || jogadores == NULL || maos == NULL || m == NULL) {
        return -1;
    }

    int qtd_roda = 0;
    NoRoda* aux = *r;
    do {
        qtd_roda++;
        aux = aux->prox;
    } while (aux != *r);
    if (qtd_roda < 4) {
        return -1;
    }

    for (int i = 0; i < 4; i++) {
        if (maos[i] == NULL || *maos[i] == NULL) {
            return -1;
        }
    }

    if (ponta_esquerda(m) == -1) {
        for (int i = 0; i < 4; i++) {
            if (tem_duplo_seis(maos[(*r)->indiceMao])) {
                break;
            }
            passa_vez(r);
        }
    }

    int vencedor = -1;
    int mao_vencedor = -1;

    while (1) {
        int cod = jogador_da_vez(r);
        int idx = (*r)->indiceMao;
        Jogador* jog = consulta_jogador(jogadores, cod);
        const char* nome = "Jogador";
        if (jog != NULL) {
            nome = jog->nome;
        }

        if (passo_a_passo) {
            printf("\n[Turno] Mão de %s (cód. %d): ", nome, cod);
            imprime_mao(maos[idx]);
        }

        Pedra escolhida;
        if (escolhe_pedra(maos[idx], ponta_esquerda(m), ponta_direita(m), &escolhida)) {
            if (!joga_na_esquerda(m, escolhida)) {
                joga_na_direita(m, escolhida);
            }
            remove_pedra_mao(maos[idx], escolhida);

            if (passo_a_passo) {
                printf("-> %s jogou [%d|%d]\nMesa: ", nome, escolhida.lado1, escolhida.lado2);
                imprime_mesa(m);
            }

            if (*maos[idx] == NULL) {
                vencedor = cod;
                mao_vencedor = idx;
                if (passo_a_passo) {
                    printf("\n>>> %s BATEU a partida! <<<\n", nome);
                }
                break;
            }
        } else if (passo_a_passo) {
            printf("-> %s PASSOU a vez.\n", nome);
        }

        if (jogo_fechado(r, maos, m)) {
            int menor_soma = -1;
            NoRoda* no = *r;
            for (int i = 0; i < 4; i++) {
                int soma = soma_pontos_mao(maos[no->indiceMao]);
                if (menor_soma == -1 || soma < menor_soma) {
                    menor_soma = soma;
                    vencedor = no->codigo;
                    mao_vencedor = no->indiceMao;
                }
                no = no->prox;
            }
            if (passo_a_passo) {
                Jogador* v = consulta_jogador(jogadores, vencedor);
                const char* nome_v = "Jogador";
                if (v != NULL) {
                    nome_v = v->nome;
                }
                printf("\n>>> JOGO FECHADO! Vencedor: %s (cód. %d) com %d pts na mão <<<\n",
                       nome_v, vencedor, menor_soma);
            }
            break;
        }

        if (passo_a_passo) {
            printf("Pressione ENTER para o próximo turno...");
            int c = getchar();
            while (c != '\n' && c != EOF) {
                c = getchar();
            }
        }

        passa_vez(r);
    }

    int pontos_adversarios = 0;
    NoRoda* no = *r;
    for (int i = 0; i < 4; i++) {
        Jogador* j = consulta_jogador(jogadores, no->codigo);
        if (j != NULL) {
            j->partidas++;
        }
        if (no->indiceMao != mao_vencedor) {
            pontos_adversarios += soma_pontos_mao(maos[no->indiceMao]);
        }
        no = no->prox;
    }

    Jogador* venc = consulta_jogador(jogadores, vencedor);
    if (venc != NULL) {
        venc->vitorias++;
        venc->pontos += pontos_adversarios;
    }

    return vencedor;
}

int joga_partida(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m) {
    return executar_partida(r, jogadores, maos, m, 0);
}

int joga_partida_passo_a_passo(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m) {
    return executar_partida(r, jogadores, maos, m, 1);
}
