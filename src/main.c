#include "includes/Domino.h"
#include "includes/ArvoreJogadores.h"
#include "includes/Mao.h"
#include "includes/Mesa.h"
#include "includes/Monte.h"
#include "includes/RodaJogadores.h"
#include "includes/Partida.h"

int main(){
    ArvJogador* Raiz = cria_cadastro_jogadores();
    Roda* roda = cria_roda();
    Monte* monte = cria_monte_completo();

    Mao* maos[4];
    for (int i = 0; i < 4; i++) maos[i] = cria_mao();

    Jogador teste[4] = {
        {10, "Seu ze", 0, 0, 0},
        {4, "Dona Lia", 0, 0, 0},
        {15, "Tonho", 0, 0, 0},
        {2, "Marta", 0, 0, 0}};
    Jogador *atual = NULL;
    int codigo_atual;

    int opcao;

    do{
        system("cls");
        printf("\n=========================================\n");
        printf("          MENU DO TORNEIO\n");
        printf("=========================================\n");
        printf("1. Cadastrar jogador\n");
        printf("2. Montar mesa (escolher os 4 jogadores da partida)\n");
        printf("3. Jogar partida passo a passo\n");
        printf("4. Jogar partida automatica\n");
        printf("5. Mostrar mesa e maos\n");
        printf("6. Consultar jogador\n");
        printf("7. Classificacao do torneio\n");
        printf("0. Sair\n");
        printf("=========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao){
            case 1:{
                //insere jogadores de teste pra não precisar ficar cadastrando;
                for(int i = 0; i < 4; i++){
                    insere_jogador(Raiz, teste[i]);
                }
                break;
                Jogador atual;

                printf("Insira o codigo do jogador: ");
                scanf("%d", &atual.codigo);
                printf("Insira o nome do jogador: ");
                scanf(" %[^\n]", atual.nome);
                atual.partidas = 0;
                atual.vitorias = 0;
                atual.pontos = 0;

                if(insere_jogador(Raiz, atual)){
                    printf("Jogador %s inserido com o codigo %d\n\n", atual.nome, atual.codigo);
                }else{
                    printf("O codigo %d já esta sendo usado!\n\n", atual.codigo);
                }

                system("pause");
                break;
            }
                
            case 2:{
                for(int i = 0; i < 4; i++){
                    system("cls");
                    printf("Jogadores disponiveis:\n\n");
                    imprime_jogadores_em_ordem(Raiz);
                    printf("Escolha um jogador pelo codigo: ");
                    scanf("%d", &codigo_atual);

                    atual = consulta_jogador(Raiz, codigo_atual);
                    if (atual == NULL) {
                        printf("Jogador nao encontrado!\n");
                        i--; // Opcional: repete a iteracao para nao perder a vaga no for
                        system("pause");
                    } else if (insere_na_roda(roda, codigo_atual)) {
                        printf("Jogador %s inserido na mesa\n", atual->nome);
                    } else {
                        printf("Erro ao inserir jogador!\n");
                    }
                }
                printf("Todos os jogadores foram inseridos\n");

                embaralha_monte(monte);
                if(distribui_pedras(monte, maos)){
                    printf("Pedras embaralhadas e distribuidas aos jogadores\n");
                }

                system("pause");
                break;
            }

            case 5:{


            }

            case 6:
                printf("Jogadores disponiveis:\n\n");
                imprime_jogadores_em_ordem(Raiz);
                printf("Digite o codigo do jogador que deseja consultar: ");
                scanf("%d", &codigo_atual);

                if(consulta_jogador(Raiz, codigo_atual) != NULL){
                    atual = consulta_jogador(Raiz, codigo_atual);

                    printf("================================\n");
                    printf("Codigo do jogador: %d\n", atual->codigo);
                    printf("Nome do jogador: %s\n", atual->nome);
                    printf("Quantidade de partidas jogadas do jogador: %d\n", atual->partidas);
                    printf("Quantidade de vitorias do jogador: %d\n", atual->vitorias);
                    printf("Total de pontos do jogador: %d\n", atual->pontos);
                    printf("================================\n");

                }else{
                    printf("Jogador de codigo %d nao encontrado ou inexistente!\n\n", atual->codigo);
                }

                system("pause");
                break;

            case 0:
                printf("Encerrando sistema...\n\n");
                break;
        }

    }while(opcao != 0);

    return 0;
}