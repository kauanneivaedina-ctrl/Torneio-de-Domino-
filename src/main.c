#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "includes/Domino.h"
#include "includes/Mesa.h"
#include "includes/Mao.h"
#include "includes/Monte.h"
#include "includes/RodaJogadores.h"
#include "includes/ArvoreJogadores.h"
#include "includes/Partida.h"

void limpa_estruturas_partida(Mesa** mesa, Roda** roda, Mao* maos[4], Monte** monte) {
    if (*mesa != NULL) {
        libera_mesa(*mesa);
        *mesa = NULL;
    }
    if (*roda != NULL) {
        libera_roda(*roda);
        *roda = NULL;
    }
    for (int i = 0; i < 4; i++) {
        if (maos[i] != NULL) {
            libera_mao(maos[i]);
            maos[i] = NULL;
        }
    }
    if (*monte != NULL) {
        free(*monte);
        *monte = NULL;
    }
}

int main() {
    ArvJogador* raiz = cria_cadastro_jogadores();
    Mesa* mesa = NULL;
    Roda* roda = NULL;
    Monte* monte = NULL;
    Mao* maos[4] = {NULL, NULL, NULL, NULL};
    int codigos_mesa[4] = {0, 0, 0, 0};
    int mesa_montada = 0;
    int partida_finalizada = 0;

    Jogador iniciais[4] = {
        {10, "Seu Ze", 0, 0, 0},
        {4, "Dona Lia", 0, 0, 0},
        {15, "Tonho", 0, 0, 0},
        {2, "Marta", 0, 0, 0}
    };
    for (int i = 0; i < 4; i++) {
        insere_jogador(raiz, iniciais[i]);
    }

    int opcao = 0;

    do {
        system("cls");
        printf("=== TORNEIO DE DOMINO ===\n");
        printf("1. Cadastrar jogador\n");
        printf("2. Montar mesa\n");
        printf("3. Jogar partida passo a passo\n");
        printf("4. Jogar partida automatica\n");
        printf("5. Mostrar mesa e maos\n");
        printf("6. Consultar jogador\n");
        printf("7. Classificacao do torneio\n");
        printf("8. Sair\n");
        printf("9. Contar pedras na mesa\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                Jogador novo;
                printf("Codigo do jogador: ");
                scanf("%d", &novo.codigo);
                printf("Nome do jogador: ");
                scanf(" %39[^\n]", novo.nome);
                novo.partidas = 0;
                novo.vitorias = 0;
                novo.pontos = 0;

                if (insere_jogador(raiz, novo)) {
                    printf("Jogador %s cadastrado com sucesso!\n", novo.nome);
                } else {
                    printf("Erro: codigo ja existente ou falha ao inserir.\n");
                }
                system("pause");
                break;
            }

            case 2: {
                limpa_estruturas_partida(&mesa, &roda, maos, &monte);
                mesa = cria_mesa();
                roda = cria_roda();
                for (int i = 0; i < 4; i++) {
                    maos[i] = cria_mao();
                }

                for (int i = 0; i < 4; i++) {
                    int cod;
                    int repetido = 0;

                    system("cls");
                    printf("Jogadores disponiveis:\n\n");
                    imprime_jogadores_em_ordem(raiz);
                    printf("\nEscolha o jogador %d pelo codigo: ", i + 1);
                    scanf("%d", &cod);

                    for (int k = 0; k < i; k++) {
                        if (codigos_mesa[k] == cod) {
                            repetido = 1;
                            break;
                        }
                    }

                    Jogador* j = consulta_jogador(raiz, cod);
                    if (j == NULL) {
                        printf("Jogador nao encontrado!\n");
                        i--;
                        system("pause");
                    } else if (repetido) {
                        printf("Esse jogador ja foi escolhido para a mesa!\n");
                        i--;
                        system("pause");
                    } else if (insere_na_roda(roda, cod)) {
                        codigos_mesa[i] = cod;
                        printf("Jogador %s inserido na mesa.\n", j->nome);
                        system("pause");
                    } else {
                        printf("Erro ao inserir jogador na roda!\n");
                        i--;
                        system("pause");
                    }
                }

                srand(7);
                monte = cria_monte_completo();
                embaralha_monte(monte);
                distribui_pedras(monte, maos);
                mesa_montada = 1;
                partida_finalizada = 0;

                printf("Mesa montada e pedras distribuidas!\n");
                system("pause");
                break;
            }

            case 3: {
                if (!mesa_montada || partida_finalizada) {
                    printf("Monte uma nova mesa primeiro (opcao 2).\n");
                } else {
                    joga_partida_passo_a_passo(roda, raiz, maos, mesa);
                    partida_finalizada = 1;
                }
                system("pause");
                break;
            }

            case 4: {
                if (!mesa_montada || partida_finalizada) {
                    printf("Monte uma nova mesa primeiro (opcao 2).\n");
                } else {
                    joga_partida(roda, raiz, maos, mesa);
                    partida_finalizada = 1;
                }
                system("pause");
                break;
            }

            case 5: {
                if (!mesa_montada) {
                    printf("Nenhuma mesa montada.\n");
                } else {
                    printf("Mesa atual:\n");
                    imprime_mesa(mesa);
                    printf("\nMaos dos jogadores:\n");
                    for (int i = 0; i < 4; i++) {
                        Jogador* j = consulta_jogador(raiz, codigos_mesa[i]);
                        printf("%s (%d): ", j ? j->nome : "?", codigos_mesa[i]);
                        imprime_mao(maos[i]);
                    }
                }
                system("pause");
                break;
            }

            case 6: {
                int cod;
                printf("Digite o codigo do jogador: ");
                scanf("%d", &cod);
                Jogador* j = consulta_jogador(raiz, cod);
                if (j == NULL) {
                    printf("Jogador nao encontrado.\n");
                } else {
                    printf("\nCodigo: %d\nNome: %s\nPartidas: %d\nVitorias: %d\nPontos: %d\n",
                           j->codigo, j->nome, j->partidas, j->vitorias, j->pontos);
                }
                system("pause");
                break;
            }

            case 7: {
                Lista* cls = gera_classificacao(raiz);
                printf("=== CLASSIFICACAO DO TORNEIO ===\n");
                imprime_classificacao(cls);
                libera_classificacao(cls);
                system("pause");
                break;
            }

            case 8: {
                limpa_estruturas_partida(&mesa, &roda, maos, &monte);
                libera_arvore(raiz);
                printf("Memoria liberada. Saindo...\n");
                break;
            }

            case 9: {
                if (!mesa_montada) {
                    printf("Nenhuma mesa montada.\n");
                } else {
                    imprime_contagem_mesa(mesa);
                }
                system("pause");
                break;
            }

            default:
                printf("Opcao invalida!\n");
                system("pause");
                break;
        }
    } while (opcao != 8);

    return 0;
}