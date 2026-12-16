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

int main(){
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
        {10, "Seu Ze", 0, 0, 0},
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

    do{
        system("cls");
        printf("\n=========================================\n");
        printf("          MENU DO TORNEIO\n");
        printf("=========================================\n");
        printf("1. Cadastrar jogador\n");
        printf("2. Montar mesa (escolher os 4 jogadores da partida)\n");
        printf("3. Jogar partida passo a passo\n");
        printf("4. Jogar partida automática\n");
        printf("5. Mostrar mesa e mãos\n");
        printf("6. Consultar jogador\n");
        printf("7. Classificacao do torneio\n");
        printf("8. Sair\n");
        printf("=========================================\n");
        printf("Escolha uma opcao: ");
        if(scanf("%d", &opcao) != 1){
            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);
            if(ch == EOF) break;
            opcao = -1;
        }

        switch(opcao){
            case 1:{
                Jogador novo;

                printf("Insira o codigo do jogador: ");
                scanf("%d", &novo.codigo);
                printf("Insira o nome do jogador: ");
                scanf(" %[^\n]", novo.nome);
                novo.partidas = 0;
                novo.vitorias = 0;
                novo.pontos = 0;

                if(insere_jogador(Raiz, novo)){
                    printf("Jogador %s inserido com o codigo %d\n\n", novo.nome, novo.codigo);
                }else{
                    printf("O codigo %d ja esta sendo usado!\n\n", novo.codigo);
                }

                system("pause");
                break;
            }

            case 2:{
                if(conta_jogadores(Raiz) < 4){
                    printf("Sao necessarios pelo menos 4 jogadores cadastrados!\n");
                    system("pause");
                    break;
                }

                libera_roda(roda);
                roda = cria_roda();

                for(int i = 0; i < 4; i++){
                    libera_mao(maos[i]);
                    maos[i] = cria_mao();
                }

                libera_mesa(mesa);
                mesa = cria_mesa();

                for(int i = 0; i < 4; i++){
                    system("cls");
                    printf("Jogadores disponiveis:\n\n");
                    imprime_jogadores_em_ordem(Raiz);
                    printf("Escolha o %do jogador pelo codigo: ", i + 1);
                    scanf("%d", &codigo_atual);

                    atual = consulta_jogador(Raiz, codigo_atual);
                    if (atual == NULL) {
                        printf("Jogador nao encontrado!\n");
                        i--;
                        system("pause");
                    } else if (insere_na_roda(roda, codigo_atual)) {
                        printf("Jogador %s inserido na mesa\n", atual->nome);
                        system("pause");
                    } else {
                        printf("Jogador ja esta na mesa!\n");
                        i--;
                        system("pause");
                    }
                }
                printf("Todos os jogadores foram inseridos\n");

                embaralha_monte(monte);
                if(distribui_pedras(monte, maos)){
                    printf("Pedras embaralhadas e distribuidas aos jogadores\n");
                }
                partida_jogada = 0;

                system("pause");
                break;
            }

            case 3:
            case 4:{
                system("cls");
                if(*roda == NULL){
                    printf("Monte a mesa antes de jogar uma partida!\n\n");
                    system("pause");
                    break;
                }

                if(partida_jogada){
                    for(int i = 0; i < 4; i++){
                        libera_mao(maos[i]);
                        maos[i] = cria_mao();
                    }
                    libera_mesa(mesa);
                    mesa = cria_mesa();

                    embaralha_monte(monte);
                    distribui_pedras(monte, maos);
                }

                define_modo_passo(opcao == 3 ? 1 : 0);
                int vencedor = joga_partida(roda, Raiz, maos, mesa);

                printf("\n===== FIM DA PARTIDA =====\n");
                printf("Mesa final:\n");
                imprime_mesa(mesa);
                printf("\n");

                atual = consulta_jogador(Raiz, vencedor);
                if(atual != NULL){
                    printf("Vencedor: %s (codigo %d)\n\n", atual->nome, atual->codigo);
                }else{
                    printf("Vencedor: codigo %d\n\n", vencedor);
                }

                partida_jogada = 1;
                system("pause");
                break;
            }

            case 5:{
                system("cls");
                if(*roda == NULL){
                    printf("Nenhuma mesa montada ainda!\n\n");
                    system("pause");
                    break;
                }

                printf("===== MESA =====\n");
                if(*mesa == NULL){
                    printf("(mesa vazia)\n");
                }else{
                    imprime_mesa(mesa);
                    printf("\n");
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
            }

            case 6:{
                system("cls");
                printf("Jogadores disponiveis:\n\n");
                imprime_jogadores_em_ordem(Raiz);
                printf("Digite o codigo do jogador que deseja consultar: ");
                scanf("%d", &codigo_atual);

                atual = consulta_jogador(Raiz, codigo_atual);
                if(atual != NULL){
                    system("cls");
                    imprime_jogador(*atual);
                }else{
                    printf("Jogador de codigo %d nao encontrado ou inexistente!\n\n", codigo_atual);
                }

                system("pause");
                break;
            }

            case 7:{
                system("cls");
                Lista* classificacao = gera_classificacao(Raiz);

                if(classificacao == NULL || *classificacao == NULL){
                    printf("Nenhum jogador cadastrado!\n\n");
                }else{
                    printf("===== CLASSIFICACAO DO TORNEIO =====\n\n");
                    int pos = 1;
                    NoLista* atual_lista = *classificacao;
                    while(atual_lista != NULL){
                        printf("%do Lugar:\n", pos++);
                        imprime_jogador(atual_lista->dado);
                        atual_lista = atual_lista->prox;
                    }
                }
                libera_lista(classificacao);

                system("pause");
                break;
            }

            case 8:
                printf("Encerrando sistema...\n\n");
                break;

            default:
                printf("Opcao invalida!\n\n");
                system("pause");
                break;
        }

    }while(opcao != 8);

    libera_arvore(Raiz);
    libera_roda(roda);
    for(int i = 0; i < 4; i++) libera_mao(maos[i]);
    libera_mesa(mesa);
    free(monte);

    return 0;
}
