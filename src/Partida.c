#include "includes/Partida.h"

static int modo_passo = 0;

void define_modo_passo(int ativo){
    modo_passo = ativo;
}

static int tem_pedra(Mao* mao, Pedra p){
    if(!mao || !*mao) return 0;

    NoMao* atual = *mao;
    while(atual != NULL){
        if(pedras_iguais(atual->dado, p)){
            return 1;
        }
        atual = atual->prox;
    }

    return 0;
}

static void atualiza_jogadores(Roda* r, ArvJogador* jogadores, Mao* maos[4], int vencedor){
    int soma = 0;
    for(int i = 0; i < 4; i++){
        if(i != vencedor){
            soma += soma_pontos_mao(maos[i]);
        }
    }

    NoRoda* atual = *r;
    for(int i = 0; i < 4; i++){
        Jogador* j = consulta_jogador(jogadores, atual->dado.codigo);
        if(j != NULL){
            j->partidas++;
            if(i == vencedor){
                j->vitorias++;
                j->pontos += soma;
            }
        }
        atual = atual->prox;
    }
}

int jogo_fechado(Roda* r, Mao* maos[4], Mesa* m){
    if(!r || !*r || !maos || !m) return 0;
    if(*m == NULL) return 0;

    int esq = ponta_esquerda(m);
    int dir = ponta_direita(m);
    Pedra tmp;

    for(int i = 0; i < 4; i++){
        if(escolhe_pedra(maos[i], esq, dir, &tmp)){
            return 0;
        }
    }

    return 1;
}

int joga_partida(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m){
    if(!r || !*r || !jogadores || !maos || !m) return -1;
    for(int i = 0; i < 4; i++){
        if(!maos[i]) return -1;
    }

    Pedra bucha_seis = {6, 6};
    int vez = -1;

    for(int i = 0; i < 4; i++){
        if(tem_pedra(maos[i], bucha_seis)){
            vez = i;
            break;
        }
    }

    if(vez == -1) return -1;

    for(int i = 0; i < vez; i++){
        passa_vez(r);
    }

    remove_pedra_mao(maos[vez], bucha_seis);
    joga_na_esquerda(m, bucha_seis);

    if(modo_passo){
        printf("Jogador %d iniciou com [6|6]\n", jogador_da_vez(r));
        imprime_mesa(m);
        printf("\n");
        system("pause");
    }

    int vencedor = -1;

    while(vencedor == -1){
        passa_vez(r);
        vez = (vez + 1) % 4;

        Pedra p;
        int esq = ponta_esquerda(m);
        int dir = ponta_direita(m);

        if(escolhe_pedra(maos[vez], esq, dir, &p)){
            if(!joga_na_esquerda(m, p)){
                joga_na_direita(m, p);
            }
            remove_pedra_mao(maos[vez], p);

            if(modo_passo){
                printf("Jogador %d jogou [%d|%d]\n", jogador_da_vez(r), p.lado1, p.lado2);
                imprime_mesa(m);
                printf("\n");
                system("pause");
            }

            if(*maos[vez] == NULL){
                vencedor = vez;
            }
        }else{
            if(modo_passo){
                printf("Jogador %d passou a vez\n", jogador_da_vez(r));
                imprime_mesa(m);
                printf("\n");
                system("pause");
            }

            if(jogo_fechado(r, maos, m)){
                int menor_soma = soma_pontos_mao(maos[0]);
                vencedor = 0;
                for(int i = 1; i < 4; i++){
                    int soma = soma_pontos_mao(maos[i]);
                    if(soma < menor_soma){
                        menor_soma = soma;
                        vencedor = i;
                    }
                }
            }
        }
    }

    while(vez != 0){
        passa_vez(r);
        vez = (vez + 1) % 4;
    }

    atualiza_jogadores(r, jogadores, maos, vencedor);

    NoRoda* aux = *r;
    for(int i = 0; i < vencedor; i++){
        aux = aux->prox;
    }

    return aux->dado.codigo;
}
