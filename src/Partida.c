#include "../includes/Partida.h"

static const char* obter_nome_jogador(ArvJogador* jogadores, int codigo) {
    Jogador* jogador = consulta_jogador(jogadores, codigo);
    if (jogador == NULL) {
        return "Jogador";
    }
    return jogador->nome;
}

static void girar_roda_ate_duplo_seis(Roda* roda, Mao* maos[4]) {
    for (int tentativa = 0; tentativa < 4; tentativa++) {
        int indice_mao = indice_jogador_da_vez(roda);
        if (indice_mao >= 0 && mao_tem_pedra(maos[indice_mao], 6, 6)) {
            break;
        }
        passa_vez(roda);
    }
}

static void apurar_vencedor_jogo_fechado(
    Roda* roda,
    Mao* maos[4],
    int* codigo_vencedor,
    int* indice_mao_vencedor,
    int* menor_soma_encontrada
) {
    int menor_soma = -1;
    NoRoda* no_roda = *roda;

    for (int i = 0; i < 4; i++) {
        int soma_atual = soma_pontos_mao(maos[no_roda->indiceMao]);
        if (menor_soma == -1 || soma_atual < menor_soma) {
            menor_soma = soma_atual;
            *codigo_vencedor = no_roda->codigo;
            *indice_mao_vencedor = no_roda->indiceMao;
        }
        no_roda = no_roda->prox;
    }

    *menor_soma_encontrada = menor_soma;
}

static void atualizar_estatisticas_partida(
    Roda* roda,
    ArvJogador* jogadores,
    Mao* maos[4],
    int codigo_vencedor,
    int indice_mao_vencedor
) {
    int pontos_adversarios = 0;
    NoRoda* no_roda = *roda;

    for (int i = 0; i < 4; i++) {
        Jogador* jogador = consulta_jogador(jogadores, no_roda->codigo);
        if (jogador != NULL) {
            jogador->partidas++;
        }

        if (no_roda->indiceMao != indice_mao_vencedor) {
            pontos_adversarios += soma_pontos_mao(maos[no_roda->indiceMao]);
        }
        no_roda = no_roda->prox;
    }

    Jogador* vencedor = consulta_jogador(jogadores, codigo_vencedor);
    if (vencedor != NULL) {
        vencedor->vitorias++;
        vencedor->pontos += pontos_adversarios;
    }
}

int jogo_fechado(Roda* roda, Mao* maos[4], Mesa* mesa) {
    if (roda == NULL || *roda == NULL || maos == NULL || mesa == NULL || *mesa == NULL) {
        return 0;
    }

    int valor_ponta_esq = ponta_esquerda(mesa);
    int valor_ponta_dir = ponta_direita(mesa);
    Pedra pedra_teste;

    for (int indice_mao = 0; indice_mao < 4; indice_mao++) {
        if (maos[indice_mao] == NULL || *maos[indice_mao] == NULL) {
            return 0;
        }
        if (escolhe_pedra(maos[indice_mao], valor_ponta_esq, valor_ponta_dir, &pedra_teste)) {
            return 0;
        }
    }

    return 1;
}

static int conduzir_partida(Roda* roda, ArvJogador* jogadores, Mao* maos[4], Mesa* mesa, int passo_a_passo) {
    if (roda == NULL || *roda == NULL || tamanho_roda(roda) < 4 || jogadores == NULL || maos == NULL || mesa == NULL) {
        return -1;
    }

    for (int indice_mao = 0; indice_mao < 4; indice_mao++) {
        if (maos[indice_mao] == NULL || *maos[indice_mao] == NULL) {
            return -1;
        }
    }

    if (ponta_esquerda(mesa) == -1) {
        girar_roda_ate_duplo_seis(roda, maos);
    }

    int codigo_vencedor = -1;
    int indice_mao_vencedor = -1;

    while (1) {
        int codigo_atual = jogador_da_vez(roda);
        int indice_mao_atual = indice_jogador_da_vez(roda);
        const char* nome_atual = obter_nome_jogador(jogadores, codigo_atual);

        if (passo_a_passo) {
            printf("\n[Turno] Mão de %s (cód. %d): ", nome_atual, codigo_atual);
            imprime_mao(maos[indice_mao_atual]);
        }

        int valor_ponta_esq = ponta_esquerda(mesa);
        int valor_ponta_dir = ponta_direita(mesa);
        Pedra pedra_escolhida;

        if (escolhe_pedra(maos[indice_mao_atual], valor_ponta_esq, valor_ponta_dir, &pedra_escolhida)) {
            if (!joga_na_esquerda(mesa, pedra_escolhida)) {
                joga_na_direita(mesa, pedra_escolhida);
            }
            remove_pedra_mao(maos[indice_mao_atual], pedra_escolhida);

            if (passo_a_passo) {
                printf("-> %s (cód. %d) jogou [%d|%d]\n",
                       nome_atual, codigo_atual,
                       pedra_escolhida.lado1, pedra_escolhida.lado2);
                printf("Mesa: ");
                imprime_mesa(mesa);
            }

            if (*maos[indice_mao_atual] == NULL) {
                codigo_vencedor = codigo_atual;
                indice_mao_vencedor = indice_mao_atual;
                if (passo_a_passo) {
                    printf("\n>>> %s BATEU a partida! <<<\n", nome_atual);
                }
                break;
            }
        } else {
            if (passo_a_passo) {
                printf("-> %s (cód. %d) PASSOU a vez.\n", nome_atual, codigo_atual);
            }
        }

        if (jogo_fechado(roda, maos, mesa)) {
            int menor_soma = 0;
            apurar_vencedor_jogo_fechado(roda, maos, &codigo_vencedor, &indice_mao_vencedor, &menor_soma);

            if (passo_a_passo) {
                const char* nome_vencedor = obter_nome_jogador(jogadores, codigo_vencedor);
                printf("\n>>> JOGO FECHADO! Vencedor com menor soma (%d pts): %s (cód. %d) <<<\n",
                       menor_soma, nome_vencedor, codigo_vencedor);
            }
            break;
        }

        if (passo_a_passo) {
            printf("Pressione ENTER para o próximo turno...");
            limpar_buffer();
        }

        passa_vez(roda);
    }

    atualizar_estatisticas_partida(roda, jogadores, maos, codigo_vencedor, indice_mao_vencedor);
    return codigo_vencedor;
}

int joga_partida(Roda* roda, ArvJogador* jogadores, Mao* maos[4], Mesa* mesa) {
    return conduzir_partida(roda, jogadores, maos, mesa, 0);
}

int joga_partida_passo_a_passo(Roda* roda, ArvJogador* jogadores, Mao* maos[4], Mesa* mesa) {
    return conduzir_partida(roda, jogadores, maos, mesa, 1);
}
