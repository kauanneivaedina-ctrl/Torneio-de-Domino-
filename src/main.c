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
    int resultado_leitura = scanf("%d", destino);
    if (resultado_leitura == EOF) {
        return -1;
    }

    limpar_buffer();
    if (resultado_leitura == 1) {
        return 1;
    }
    return 0;
}

static int ler_codigo_com_mensagem(const char* mensagem, int* codigo, int* fim_da_entrada) {
    printf("%s", mensagem);
    int resultado_leitura = ler_inteiro(codigo);

    if (resultado_leitura == -1) {
        *fim_da_entrada = 1;
        return 0;
    }
    if (resultado_leitura == 0) {
        printf("Código inválido!\n");
        return 0;
    }
    return 1;
}

static void listar_jogadores_disponiveis(ArvJogador* cadastro_jogadores) {
    printf("\nJogadores disponíveis:\n");
    imprime_jogadores_em_ordem(cadastro_jogadores);
}

static void mostrar_mesa_e_maos(Roda* roda, ArvJogador* cadastro_jogadores, Mao* maos[4], Mesa* mesa) {
    printf("\n--- MESA ATUAL ---\n");
    imprime_mesa(mesa);

    int quantidade_jogadores = tamanho_roda(roda);
    if (quantidade_jogadores == 0) {
        printf("\nNenhum jogador na mesa no momento.\n");
        return;
    }

    printf("\n--- MÃOS DOS JOGADORES ---\n");
    NoRoda* no_roda = *roda;
    for (int i = 0; i < quantidade_jogadores; i++) {
        Jogador* jogador = consulta_jogador(cadastro_jogadores, no_roda->codigo);
        const char* nome_jogador = "Jogador";
        if (jogador != NULL) {
            nome_jogador = jogador->nome;
        }

        int pontos_mao = soma_pontos_mao(maos[no_roda->indiceMao]);
        printf("%s (Cód. %d) [%d pts]: ", nome_jogador, no_roda->codigo, pontos_mao);
        imprime_mao(maos[no_roda->indiceMao]);
        no_roda = no_roda->prox;
    }
}

static void exibir_menu_principal(void) {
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
    printf("10. Estatísticas gerais do torneio\n");
    printf("=========================================\n");
    printf("Escolha uma opção: ");
}

static void opcao_cadastrar_jogador(ArvJogador* cadastro_jogadores, int* fim_da_entrada) {
    Jogador novo_jogador;

    if (!ler_codigo_com_mensagem("Insira o código do jogador: ", &novo_jogador.codigo, fim_da_entrada)) {
        return;
    }

    printf("Insira o nome do jogador: ");
    int resultado_leitura = scanf(" %39[^\n]", novo_jogador.nome);
    if (resultado_leitura == EOF) {
        *fim_da_entrada = 1;
        return;
    }
    limpar_buffer();
    if (resultado_leitura != 1) {
        printf("Nome inválido!\n");
        return;
    }

    novo_jogador.partidas = 0;
    novo_jogador.vitorias = 0;
    novo_jogador.pontos = 0;

    if (insere_jogador(cadastro_jogadores, novo_jogador)) {
        printf("Jogador %s inserido com o código %d.\n", novo_jogador.nome, novo_jogador.codigo);
    } else {
        printf("O código %d já está sendo usado!\n", novo_jogador.codigo);
    }
}

static int preencher_mesa_e_distribuir(
    ArvJogador* cadastro_jogadores,
    Roda* roda,
    Mao* maos[4],
    Monte* monte,
    int* fim_da_entrada
) {
    for (int vaga = 0; vaga < 4; vaga++) {
        int codigo_atual = 0;
        char mensagem[64];

        listar_jogadores_disponiveis(cadastro_jogadores);
        snprintf(mensagem, sizeof(mensagem), "Escolha o %dº jogador pelo código: ", vaga + 1);

        if (!ler_codigo_com_mensagem(mensagem, &codigo_atual, fim_da_entrada)) {
            if (*fim_da_entrada) {
                return 0;
            }
            vaga--;
            continue;
        }

        Jogador* jogador_encontrado = consulta_jogador(cadastro_jogadores, codigo_atual);
        if (jogador_encontrado == NULL) {
            printf("Jogador não encontrado!\n");
            vaga--;
        } else if (insere_na_roda(roda, codigo_atual)) {
            printf("Jogador %s inserido na mesa.\n", jogador_encontrado->nome);
        } else {
            printf("Jogador já está na mesa! Escolha outro.\n");
            vaga--;
        }
    }

    embaralha_monte(monte);
    if (distribui_pedras(monte, maos)) {
        printf("\nPedras embaralhadas e distribuídas aos 4 jogadores.\n");
        return 1;
    }

    printf("\nErro ao distribuir pedras!\n");
    return 0;
}

static void opcao_jogar_partida(
    Roda* roda,
    ArvJogador* cadastro_jogadores,
    Mao* maos[4],
    Mesa* mesa,
    int passo_a_passo
) {
    int codigo_vencedor;
    if (passo_a_passo) {
        codigo_vencedor = joga_partida_passo_a_passo(roda, cadastro_jogadores, maos, mesa);
        printf("\n=== FIM DA PARTIDA ===\n");
    } else {
        codigo_vencedor = joga_partida(roda, cadastro_jogadores, maos, mesa);
        printf("\n=== FIM DA PARTIDA AUTOMÁTICA ===\n");
    }

    Jogador* vencedor = consulta_jogador(cadastro_jogadores, codigo_vencedor);
    if (vencedor != NULL) {
        printf("Vencedor: %s (Cód. %d) | Vitórias: %d | Pontos totais: %d\n",
               vencedor->nome, codigo_vencedor, vencedor->vitorias, vencedor->pontos);
    } else {
        printf("Vencedor: Desconhecido (Cód. %d) | Vitórias: 0 | Pontos totais: 0\n",
               codigo_vencedor);
    }

    printf("Mesa final: ");
    imprime_mesa(mesa);
}

static void opcao_consultar_jogador(ArvJogador* cadastro_jogadores, int* fim_da_entrada) {
    if (total_jogadores(cadastro_jogadores) == 0) {
        printf("Nenhum jogador cadastrado!\n");
        return;
    }

    int codigo_atual = 0;
    listar_jogadores_disponiveis(cadastro_jogadores);
    if (!ler_codigo_com_mensagem("Digite o código do jogador que deseja consultar: ", &codigo_atual, fim_da_entrada)) {
        return;
    }

    Jogador* jogador_encontrado = consulta_jogador(cadastro_jogadores, codigo_atual);
    if (jogador_encontrado != NULL) {
        printf("\n");
        imprime_jogador(*jogador_encontrado);
    } else {
        printf("Jogador de código %d não encontrado ou inexistente!\n", codigo_atual);
    }
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    srand(7);

    ArvJogador* cadastro_jogadores = cria_cadastro_jogadores();
    Roda* roda = cria_roda();
    Monte* monte = cria_monte_completo();
    Mesa* mesa = cria_mesa();

    Mao* maos[4];
    for (int i = 0; i < 4; i++) {
        maos[i] = cria_mao();
    }

    Jogador jogadores_teste[4] = {
        {10, "Seu Zé", 0, 0, 0},
        {4, "Dona Lia", 0, 0, 0},
        {15, "Tonho", 0, 0, 0},
        {2, "Marta", 0, 0, 0}
    };
    for(int i = 0; i < 4; i++){
        insere_jogador(Raiz, teste[i]);
    }

    Jogador *atual = NULL;
    int codigo_atual;
    int partida_jogada = 0;
    int opcao;

    do {
        exibir_menu_principal();

        int resultado_leitura = ler_inteiro(&opcao);
        if (resultado_leitura == -1) {
            printf("\nFim da entrada detectado. Encerrando sistema...\n");
            break;
        }
        if (resultado_leitura == 0) {
            printf("Entrada inválida! Digite um número.\n");
            opcao = -1;
        }

        int fim_da_entrada = 0;

        switch (opcao) {
            case 1:
                opcao_cadastrar_jogador(cadastro_jogadores, &fim_da_entrada);
                break;

            case 2:
                if (total_jogadores(cadastro_jogadores) < 4) {
                    printf("Cadastre pelo menos 4 jogadores antes de montar a mesa!\n");
                    mesa_pronta = 0;
                    break;
                }

                libera_roda(roda);
                roda = cria_roda();

                for(int i = 0; i < 4; i++){
                    libera_mao(maos[i]);
                    maos[i] = cria_mao();
                }

                mesa_pronta = preencher_mesa_e_distribuir(
                    cadastro_jogadores, roda, maos, monte, &fim_da_entrada
                );
                break;

            case 3:
            case 4:
                if (!mesa_pronta) {
                    printf("Monte a mesa (opção 2) antes de iniciar uma partida!\n");
                } else {
                    int passo_a_passo = (opcao == 3);
                    opcao_jogar_partida(roda, cadastro_jogadores, maos, mesa, passo_a_passo);
                    mesa_pronta = 0;
                }

                printf("\n===== MAOS DOS JOGADORES =====\n");
                NoRoda* atual_roda = *roda;
                for(int i = 0; i < 4; i++){
                    Jogador* j = consulta_jogador(Raiz, atual_roda->dado.codigo);
                    if(j != NULL){
                        printf("%s (Cod %d): ", j->nome, j->codigo);
                    }else{
                        printf("Jogador %d: ", atual_roda->dado.codigo);
                    }
                    imprime_mao(maos[i]);
                    atual_roda = atual_roda->prox;
                }
                printf("\n");

                system("pause");
                break;

            case 5:
                mostrar_mesa_e_maos(roda, cadastro_jogadores, maos, mesa);
                break;

            case 6:
                opcao_consultar_jogador(cadastro_jogadores, &fim_da_entrada);
                break;

            case 7: {
                Lista* classificacao = gera_classificacao(cadastro_jogadores);
                imprime_classificacao(classificacao);
                libera_lista_classificacao(classificacao);
                break;
            }

            case 8:
                printf("Encerrando sistema...\n");
                break;

            case 9: {
                int inseridos = 0;
                for (int i = 0; i < 4; i++) {
                    if (insere_jogador(cadastro_jogadores, jogadores_teste[i])) {
                        inseridos++;
                    }
                }
                libera_lista(classificacao);

                system("pause");
                break;
            }

            case 10:
                imprime_estatisticas_torneio(cadastro_jogadores);
                break;

            default:
                printf("Opção inválida! Escolha de 1 a 10.\n");
                break;
        }

        if (fim_da_entrada) {
            printf("\nFim da entrada detectado. Encerrando sistema...\n");
            opcao = 8;
        }

    }while(opcao != 8);

    libera_arvore(Raiz);
    libera_roda(roda);
    libera_monte(monte);
    libera_cadastro_jogadores(cadastro_jogadores);

    return 0;
}
