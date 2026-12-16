#include "../includes/Partida.h"

int jogo_fechado(Roda* r, Mao* maos[4], Mesa* m) {
    if (!r || !*r || !maos || !m || !*m) return 0;

    int esq = ponta_esquerda(m);
    int dir = ponta_direita(m);
    Pedra temp;

    for (int i = 0; i < 4; i++) {
        if (!maos[i] || !*maos[i]) {
            return 0;
        }
        if (escolhe_pedra(maos[i], esq, dir, &temp)) {
            return 0;
        }
    }

    return 1;
}

static int conduzir_partida(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m, int passo_a_passo) {
    if (!r || !*r || tamanho_roda(r) < 4 || !jogadores || !maos || !m) return -1;

    for (int i = 0; i < 4; i++) {
        if (!maos[i] || !*maos[i]) {
            return -1;
        }
    }

    // Se a mesa está vazia, gira a roda até o jogador com [6|6]
    if (ponta_esquerda(m) == -1) {
        for (int i = 0; i < 4; i++) {
            int idx = indice_jogador_da_vez(r);
            if (idx >= 0 && mao_tem_pedra(maos[idx], 6, 6)) {
                break;
            }
            passa_vez(r);
        }
    }

    int cod_vencedor = -1;
    int idx_vencedor = -1;

    while (1) {
        int cod_atual = jogador_da_vez(r);
        int idx_atual = indice_jogador_da_vez(r);
        Jogador* jog_atual = consulta_jogador(jogadores, cod_atual);

        if (passo_a_passo) {
            printf("\n[Turno] Mão de %s (cód. %d): ",
                   jog_atual ? jog_atual->nome : "Jogador", cod_atual);
            imprime_mao(maos[idx_atual]);
        }

        int esq = ponta_esquerda(m);
        int dir = ponta_direita(m);
        Pedra escolhida;

        if (escolhe_pedra(maos[idx_atual], esq, dir, &escolhida)) {
            if (!joga_na_esquerda(m, escolhida)) {
                joga_na_direita(m, escolhida);
            }
            remove_pedra_mao(maos[idx_atual], escolhida);

            if (passo_a_passo) {
                printf("-> %s (cód. %d) jogou [%d|%d]\n",
                       jog_atual ? jog_atual->nome : "Jogador",
                       cod_atual, escolhida.lado1, escolhida.lado2);
                printf("Mesa: ");
                imprime_mesa(m);
            }

            if (*maos[idx_atual] == NULL) {
                cod_vencedor = cod_atual;
                idx_vencedor = idx_atual;
                if (passo_a_passo) {
                    printf("\n>>> %s BATEU a partida! <<<\n",
                           jog_atual ? jog_atual->nome : "Jogador");
                }
                break;
            }
        } else {
            if (passo_a_passo) {
                printf("-> %s (cód. %d) PASSOU a vez.\n",
                       jog_atual ? jog_atual->nome : "Jogador", cod_atual);
            }
        }

        if (jogo_fechado(r, maos, m)) {
            int menor_soma = -1;
            NoRoda* aux = *r;

            for (int i = 0; i < 4; i++) {
                int soma = soma_pontos_mao(maos[aux->indiceMao]);
                if (menor_soma == -1 || soma < menor_soma) {
                    menor_soma = soma;
                    cod_vencedor = aux->codigo;
                    idx_vencedor = aux->indiceMao;
                }
                aux = aux->prox;
            }

            if (passo_a_passo) {
                Jogador* v = consulta_jogador(jogadores, cod_vencedor);
                printf("\n>>> JOGO FECHADO! Vencedor com menor soma (%d pts): %s (cód. %d) <<<\n",
                       menor_soma, v ? v->nome : "Jogador", cod_vencedor);
            }
            break;
        }

        if (passo_a_passo) {
            printf("Pressione ENTER para o próximo turno...");
            limpar_buffer();
        }

        passa_vez(r);
    }

    int pontos_adversarios = 0;
    NoRoda* aux = *r;
    for (int i = 0; i < 4; i++) {
        Jogador* j = consulta_jogador(jogadores, aux->codigo);
        if (j != NULL) {
            j->partidas++;
        }
        if (aux->indiceMao != idx_vencedor) {
            pontos_adversarios += soma_pontos_mao(maos[aux->indiceMao]);
        }
        aux = aux->prox;
    }

    Jogador* vencedor = consulta_jogador(jogadores, cod_vencedor);
    if (vencedor != NULL) {
        vencedor->vitorias++;
        vencedor->pontos += pontos_adversarios;
    }

    return cod_vencedor;
}

int joga_partida(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m) {
    return conduzir_partida(r, jogadores, maos, m, 0);
}

int joga_partida_passo_a_passo(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m) {
    return conduzir_partida(r, jogadores, maos, m, 1);
}
