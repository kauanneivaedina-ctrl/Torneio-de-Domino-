#include <stdio.h>
#include <stdlib.h>
#include "includes/Partida.h"

int jogo_fechado(Roda* r, Mao* maos[4], Mesa* m) {
    if (!r || !maos || !m) return 1;

    int esq = ponta_esquerda(m);
    int dir = ponta_direita(m);
    Pedra aux;

    for (int i = 0; i < 4; i++) {
        if (maos[i] != NULL && escolhe_pedra(maos[i], esq, dir, &aux)) {
            return 0;
        }
    }

    return 1;
}

int executa_partida(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m, int passo_a_passo) {
    if (!r || !jogadores || !maos || !m) return -1;

    int codigos[4];
    int qtd[4] = {7, 7, 7, 7};

    for (int i = 0; i < 4; i++) {
        codigos[i] = jogador_da_vez(r);
        passa_vez(r);
    }

    int idx = 0;
    Pedra dupla6 = {6, 6};

    if (ponta_esquerda(m) == -1) {
        for (int i = 0; i < 4; i++) {
            if (remove_pedra_mao(maos[i], dupla6)) {
                idx = i;
                while (jogador_da_vez(r) != codigos[idx]) {
                    passa_vez(r);
                }
                joga_na_esquerda(m, dupla6);
                qtd[idx]--;

                Jogador* j = consulta_jogador(jogadores, codigos[idx]);
                printf("Jogador %s (%d) abriu com [6|6]\n", j ? j->nome : "?", codigos[idx]);
                imprime_mesa(m);

                if (passo_a_passo) {
                    system("pause");
                }

                passa_vez(r);
                idx = (idx + 1) % 4;
                break;
            }
        }
    }

    int vencedor_idx = -1;
    int passes = 0;

    while (vencedor_idx == -1) {
        if (jogo_fechado(r, maos, m)) {
            break;
        }

        int esq = ponta_esquerda(m);
        int dir = ponta_direita(m);
        Pedra p;
        Jogador* j = consulta_jogador(jogadores, codigos[idx]);

        if (escolhe_pedra(maos[idx], esq, dir, &p)) {
            if (!joga_na_esquerda(m, p)) {
                joga_na_direita(m, p);
            }
            remove_pedra_mao(maos[idx], p);
            qtd[idx]--;
            passes = 0;

            printf("Jogador %s (%d) jogou [%d|%d]\n", j ? j->nome : "?", codigos[idx], p.lado1, p.lado2);
            imprime_mesa(m);

            if (qtd[idx] == 0) {
                vencedor_idx = idx;
                printf("\nBatida! Vencedor: %s (%d)\n", j ? j->nome : "?", codigos[idx]);
                break;
            }
        } else {
            passes++;
            printf("Jogador %s (%d) passou a vez.\n", j ? j->nome : "?", codigos[idx]);
            if (passes >= 4) {
                break;
            }
        }

        if (passo_a_passo) {
            system("pause");
        }

        passa_vez(r);
        idx = (idx + 1) % 4;
    }

    if (vencedor_idx == -1) {
        int menor_soma = soma_pontos_mao(maos[0]);
        vencedor_idx = 0;
        for (int i = 1; i < 4; i++) {
            int s = soma_pontos_mao(maos[i]);
            if (s < menor_soma) {
                menor_soma = s;
                vencedor_idx = i;
            }
        }
        Jogador* jv = consulta_jogador(jogadores, codigos[vencedor_idx]);
        printf("\nJogo fechado! Vencedor pela menor soma (%d): %s (%d)\n",
               menor_soma, jv ? jv->nome : "?", codigos[vencedor_idx]);
    }

    int pontos_ganhos = 0;
    for (int i = 0; i < 4; i++) {
        Jogador* j = consulta_jogador(jogadores, codigos[i]);
        if (j != NULL) {
            j->partidas++;
        }
        if (i != vencedor_idx) {
            pontos_ganhos += soma_pontos_mao(maos[i]);
        }
    }

    Jogador* vencedor = consulta_jogador(jogadores, codigos[vencedor_idx]);
    if (vencedor != NULL) {
        vencedor->vitorias++;
        vencedor->pontos += pontos_ganhos;
    }

    printf("Pontos somados ao vencedor: %d\n", pontos_ganhos);
    return codigos[vencedor_idx];
}

int joga_partida(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m) {
    return executa_partida(r, jogadores, maos, m, 0);
}

int joga_partida_passo_a_passo(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m) {
    return executa_partida(r, jogadores, maos, m, 1);
}