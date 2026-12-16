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

static void limpar_entrada(void) {
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

static int ler_inteiro(int* valor) {
    int res = scanf("%d", valor);
    if (res == EOF) {
        return -1;
    }
    limpar_entrada();
    return res == 1;
}

static void mostrar_mesa_e_maos(Roda* roda, ArvJogador* cadastro, Mao* maos[4], Mesa* mesa) {
    printf("\n--- MESA ATUAL ---\n");
    imprime_mesa(mesa);

    if (roda == NULL || *roda == NULL) {
        printf("\nNenhum jogador na mesa no momento.\n");
        return;
    }

    printf("\n--- MÃOS DOS JOGADORES ---\n");
    NoRoda* no = *roda;
    do {
        Jogador* j = consulta_jogador(cadastro, no->codigo);
        const char* nome = "Jogador";
        if (j != NULL) {
            nome = j->nome;
        }
        printf("%s (Cód. %d) [%d pts]: ", nome, no->codigo, soma_pontos_mao(maos[no->indiceMao]));
        imprime_mao(maos[no->indiceMao]);
        no = no->prox;
    } while (no != *roda);
}

static void exibir_menu(void) {
    printf("\n=========================================\n");
    printf("             MENU DO TORNEIO\n");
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
    printf("10. Contagem de números na mesa\n");
    printf("=========================================\n");
    printf("Escolha uma opção: ");
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    srand(7);

    ArvJogador* cadastro = cria_cadastro_jogadores();
    Roda* roda = cria_roda();
    Monte* monte = cria_monte_completo();
    Mesa* mesa = cria_mesa();
    Mao* maos[4];
    for (int i = 0; i < 4; i++) {
        maos[i] = cria_mao();
    }

    Jogador testes[4] = {
        {10, "Seu Zé", 0, 0, 0},
        {4, "Dona Lia", 0, 0, 0},
        {15, "Tonho", 0, 0, 0},
        {2, "Marta", 0, 0, 0}
    };

    int mesa_pronta = 0;
    int opcao = 0;

    while (opcao != 8) {
        exibir_menu();
        int res = ler_inteiro(&opcao);
        if (res == -1) {
            break;
        }
        if (res == 0) {
            printf("Entrada inválida! Digite um número.\n");
            continue;
        }

        switch (opcao) {
            case 1: {
                Jogador novo = {0, "", 0, 0, 0};
                printf("Código do jogador: ");
                res = ler_inteiro(&novo.codigo);
                if (res == -1) {
                    opcao = 8;
                    break;
                }
                if (res == 0) {
                    printf("Código inválido!\n");
                    break;
                }

                printf("Nome do jogador: ");
                res = scanf(" %39[^\n]", novo.nome);
                if (res == EOF) {
                    opcao = 8;
                    break;
                }
                limpar_entrada();
                if (res != 1) {
                    printf("Nome inválido!\n");
                    break;
                }

                if (insere_jogador(cadastro, novo)) {
                    printf("Jogador %s (Cód. %d) cadastrado.\n", novo.nome, novo.codigo);
                } else {
                    printf("O código %d já está em uso!\n", novo.codigo);
                }
                break;
            }

            case 2: {
                if (total_jogadores(cadastro) < 4) {
                    printf("Cadastre pelo menos 4 jogadores antes de montar a mesa!\n");
                    mesa_pronta = 0;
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

                printf("\nJogadores cadastrados:\n");
                imprime_jogadores_em_ordem(cadastro);

                int vaga = 0;
                while (vaga < 4) {
                    int cod = 0;
                    printf("Código do %dº jogador: ", vaga + 1);
                    res = ler_inteiro(&cod);
                    if (res == -1) {
                        opcao = 8;
                        break;
                    }
                    if (res == 0) {
                        printf("Código inválido!\n");
                        continue;
                    }

                    Jogador* j = consulta_jogador(cadastro, cod);
                    if (j == NULL) {
                        printf("Jogador não encontrado!\n");
                    } else if (!insere_na_roda(roda, cod)) {
                        printf("Jogador já está na mesa! Escolha outro.\n");
                    } else {
                        printf("Jogador %s inserido na mesa.\n", j->nome);
                        vaga++;
                    }
                }

                if (opcao != 8) {
                    embaralha_monte(monte);
                    if (distribui_pedras(monte, maos)) {
                        mesa_pronta = 1;
                        printf("\nPedras embaralhadas e distribuídas aos 4 jogadores.\n");
                    }
                }
                break;
            }

            case 3:
            case 4: {
                if (!mesa_pronta) {
                    printf("Monte a mesa (opção 2) antes de iniciar uma partida!\n");
                    break;
                }
                int cod_venc;
                if (opcao == 3) {
                    cod_venc = joga_partida_passo_a_passo(roda, cadastro, maos, mesa);
                } else {
                    cod_venc = joga_partida(roda, cadastro, maos, mesa);
                }

                printf("\n=== FIM DA PARTIDA ===\n");
                Jogador* v = consulta_jogador(cadastro, cod_venc);
                if (v != NULL) {
                    printf("Vencedor: %s (Cód. %d) | Vitórias: %d | Pontos totais: %d\n",
                           v->nome, cod_venc, v->vitorias, v->pontos);
                }
                printf("Mesa final: ");
                imprime_mesa(mesa);
                mesa_pronta = 0;
                break;
            }

            case 5:
                mostrar_mesa_e_maos(roda, cadastro, maos, mesa);
                break;

            case 6: {
                if (*cadastro == NULL) {
                    printf("Nenhum jogador cadastrado!\n");
                    break;
                }
                int cod = 0;
                printf("Código do jogador para consulta: ");
                res = ler_inteiro(&cod);
                if (res == -1) {
                    opcao = 8;
                    break;
                }
                if (res == 0) {
                    printf("Código inválido!\n");
                    break;
                }
                Jogador* j = consulta_jogador(cadastro, cod);
                if (j != NULL) {
                    printf("\nCód: %d | Nome: %s | Partidas: %d | Vitórias: %d | Pontos: %d\n",
                           j->codigo, j->nome, j->partidas, j->vitorias, j->pontos);
                } else {
                    printf("Jogador de código %d não encontrado!\n", cod);
                }
                break;
            }

            case 7: {
                Lista* lista = gera_classificacao(cadastro);
                imprime_classificacao(lista);
                libera_lista_classificacao(lista);
                break;
            }

            case 8:
                printf("Encerrando sistema...\n");
                break;

            case 9: {
                int inseridos = 0;
                for (int i = 0; i < 4; i++) {
                    if (insere_jogador(cadastro, testes[i])) {
                        inseridos++;
                    }
                }
                printf("%d jogador(es) de teste inserido(s).\n", inseridos);
                break;
            }

            case 10:
                imprime_contagem_mesa(mesa);
                break;

            default:
                printf("Opção inválida! Escolha de 1 a 10.\n");
                break;
        }
    }

    libera_mesa(mesa);
    for (int i = 0; i < 4; i++) {
        libera_mao(maos[i]);
    }
    libera_roda(roda);
    libera_monte(monte);
    libera_cadastro_jogadores(cadastro);

    return 0;
}
