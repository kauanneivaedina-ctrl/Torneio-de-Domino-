#include "../includes/Domino.h"
#include "../includes/ArvoreJogadores.h"
#include "../includes/Mao.h"
#include "../includes/Mesa.h"
#include "../includes/Monte.h"
#include "../includes/RodaJogadores.h"
#include "../includes/Partida.h"

#ifdef _WIN32
#include <windows.h>
#endif

static int ler_inteiro(int* destino) {
    int res = scanf("%d", destino);
    if (res == EOF) {
        return -1;
    }
    limpar_buffer();
    return res == 1 ? 1 : 0;
}

static int ler_codigo_com_prompt(const char* prompt, int* codigo, int* sair_por_eof) {
    printf("%s", prompt);
    int res = ler_inteiro(codigo);
    if (res == -1) {
        *sair_por_eof = 1;
        return 0;
    }
    if (res == 0) {
        printf("Código inválido!\n");
        return 0;
    }
    return 1;
}

static void listar_jogadores_disponiveis(ArvJogador* raiz) {
    printf("\nJogadores disponíveis:\n");
    imprime_jogadores_em_ordem(raiz);
}

static void mostrar_mesa_e_maos(Roda* roda, ArvJogador* raiz, Mao* maos[4], Mesa* mesa) {
    printf("\n--- MESA ATUAL ---\n");
    imprime_mesa(mesa);

    int qtd = tamanho_roda(roda);
    if (qtd == 0) {
        printf("\nNenhum jogador na mesa no momento.\n");
        return;
    }

    printf("\n--- MÃOS DOS JOGADORES ---\n");
    NoRoda* aux = *roda;
    for (int i = 0; i < qtd; i++) {
        Jogador* j = consulta_jogador(raiz, aux->codigo);
        printf("%s (Cód. %d) [%d pts]: ",
               j ? j->nome : "Jogador",
               aux->codigo,
               soma_pontos_mao(maos[aux->indiceMao]));
        imprime_mao(maos[aux->indiceMao]);
        aux = aux->prox;
    }
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    srand(7);

    ArvJogador* Raiz = cria_cadastro_jogadores();
    Roda* roda = cria_roda();
    Monte* monte = cria_monte_completo();
    Mesa* mesa = cria_mesa();

    Mao* maos[4];
    for (int i = 0; i < 4; i++) {
        maos[i] = cria_mao();
    }

    Jogador teste[4] = {
        {10, "Seu Zé", 0, 0, 0},
        {4, "Dona Lia", 0, 0, 0},
        {15, "Tonho", 0, 0, 0},
        {2, "Marta", 0, 0, 0}
    };

    int mesa_pronta = 0;
    int opcao = 0;

    do {
        printf("\n=========================================\n");
        printf("          MENU DO TORNEIO\n");
        printf("=========================================\n");
        printf("1. Cadastrar jogador\n");
        printf("2. Montar mesa (escolher os 4 jogadores da partida)\n");
        printf("3. Jogar partida passo a passo\n");
        printf("4. Jogar partida automática\n");
        printf("5. Mostrar mesa e mãos\n");
        printf("6. Consultar jogador\n");
        printf("7. Classificação do torneio\n");
        printf("8. Sair\n");
        printf("9. Carregar jogadores do cenário de teste (10, 4, 15, 2)\n");
        printf("=========================================\n");
        printf("Escolha uma opção: ");

        int leitura = ler_inteiro(&opcao);
        if (leitura == -1) {
            printf("\nFim da entrada detectado. Encerrando sistema...\n");
            break;
        }
        if (leitura == 0) {
            printf("Entrada inválida! Digite um número.\n");
            opcao = -1;
            continue;
        }

        switch (opcao) {
            case 1: {
                Jogador novo;
                int eof = 0;
                if (!ler_codigo_com_prompt("Insira o código do jogador: ", &novo.codigo, &eof)) {
                    if (eof) opcao = 8;
                    break;
                }

                printf("Insira o nome do jogador: ");
                int res_nome = scanf(" %39[^\n]", novo.nome);
                if (res_nome == EOF) {
                    opcao = 8;
                    break;
                }
                limpar_buffer();
                if (res_nome != 1) {
                    printf("Nome inválido!\n");
                    break;
                }

                novo.partidas = 0;
                novo.vitorias = 0;
                novo.pontos = 0;

                if (insere_jogador(Raiz, novo)) {
                    printf("Jogador %s inserido com o código %d.\n", novo.nome, novo.codigo);
                } else {
                    printf("O código %d já está sendo usado!\n", novo.codigo);
                }
                break;
            }

            case 2: {
                if (total_jogadores(Raiz) < 4) {
                    printf("Cadastre pelo menos 4 jogadores antes de montar a mesa!\n");
                    break;
                }

                libera_roda(roda);
                roda = cria_roda();
                libera_mesa(mesa);
                mesa = cria_mesa();
                for (int i = 0; i < 4; i++) {
                    libera_mao(maos[i]);
                    maos[i] = cria_mao();
                }
                mesa_pronta = 0;

                int abortar = 0;
                for (int i = 0; i < 4; i++) {
                    int codigo_atual;
                    char prompt[64];
                    listar_jogadores_disponiveis(Raiz);
                    snprintf(prompt, sizeof(prompt), "Escolha o %dº jogador pelo código: ", i + 1);

                    if (!ler_codigo_com_prompt(prompt, &codigo_atual, &abortar)) {
                        if (abortar) {
                            opcao = 8;
                            break;
                        }
                        i--;
                        continue;
                    }

                    Jogador* atual = consulta_jogador(Raiz, codigo_atual);
                    if (atual == NULL) {
                        printf("Jogador não encontrado!\n");
                        i--;
                    } else if (insere_na_roda(roda, codigo_atual)) {
                        printf("Jogador %s inserido na mesa.\n", atual->nome);
                    } else {
                        printf("Jogador já está na mesa! Escolha outro.\n");
                        i--;
                    }
                }

                if (abortar) {
                    libera_roda(roda);
                    roda = cria_roda();
                    break;
                }

                embaralha_monte(monte);
                if (distribui_pedras(monte, maos)) {
                    printf("\nPedras embaralhadas e distribuídas aos 4 jogadores.\n");
                    mesa_pronta = 1;
                } else {
                    printf("\nErro ao distribuir pedras!\n");
                }
                break;
            }

            case 3:
            case 4: {
                if (!mesa_pronta) {
                    printf("Monte a mesa (opção 2) antes de iniciar uma partida!\n");
                    break;
                }

                int passo_a_passo = (opcao == 3);
                int cod_vencedor = passo_a_passo
                    ? joga_partida_passo_a_passo(roda, Raiz, maos, mesa)
                    : joga_partida(roda, Raiz, maos, mesa);
                Jogador* vencedor = consulta_jogador(Raiz, cod_vencedor);

                printf("\n=== FIM DA PARTIDA%s ===\n",
                       passo_a_passo ? "" : " AUTOMÁTICA");
                printf("Vencedor: %s (Cód. %d) | Vitórias: %d | Pontos totais: %d\n",
                       vencedor ? vencedor->nome : "Desconhecido",
                       cod_vencedor,
                       vencedor ? vencedor->vitorias : 0,
                       vencedor ? vencedor->pontos : 0);
                printf("Mesa final: ");
                imprime_mesa(mesa);
                mesa_pronta = 0;
                break;
            }

            case 5: {
                mostrar_mesa_e_maos(roda, Raiz, maos, mesa);
                break;
            }

            case 6: {
                if (total_jogadores(Raiz) == 0) {
                    printf("Nenhum jogador cadastrado!\n");
                    break;
                }

                int codigo_atual;
                int eof = 0;
                listar_jogadores_disponiveis(Raiz);
                if (!ler_codigo_com_prompt("Digite o código do jogador que deseja consultar: ", &codigo_atual, &eof)) {
                    if (eof) opcao = 8;
                    break;
                }

                Jogador* atual = consulta_jogador(Raiz, codigo_atual);
                if (atual != NULL) {
                    printf("\n");
                    imprime_jogador(*atual);
                } else {
                    printf("Jogador de código %d não encontrado ou inexistente!\n", codigo_atual);
                }
                break;
            }

            case 7: {
                Lista* rank = gera_classificacao(Raiz);
                imprime_classificacao(rank);
                libera_lista_classificacao(rank);
                break;
            }

            case 8: {
                printf("Encerrando sistema...\n");
                break;
            }

            case 9: {
                int inseridos = 0;
                for (int i = 0; i < 4; i++) {
                    if (insere_jogador(Raiz, teste[i])) {
                        inseridos++;
                    }
                }
                printf("%d jogador(es) de teste inserido(s) no cadastro.\n", inseridos);
                break;
            }

            default:
                printf("Opção inválida! Escolha de 1 a 9.\n");
                break;
        }
    } while (opcao != 8);

    libera_mesa(mesa);
    for (int i = 0; i < 4; i++) {
        libera_mao(maos[i]);
    }
    libera_roda(roda);
    libera_monte(monte);
    libera_cadastro_jogadores(Raiz);

    return 0;
}
