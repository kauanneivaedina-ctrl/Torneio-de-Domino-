#include "includes/Monte.h"

Monte* cria_monte_completo(){
    Monte* mt = malloc(sizeof(Monte));
    if(!mt) return NULL;

    for (int i = TOTAL_PEDRAS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Pedra temp = mt->dados[i];
        mt->dados[i] = mt->dados[j];
        mt->dados[j] = temp;
    }
}

Monte* cria_monte_completo() {
    Monte* monte = malloc(sizeof(Monte));
    if (monte == NULL) {
        return NULL;
    }

    int posicao_monte = 0;

    for (int lado_menor = 0; lado_menor <= 6; lado_menor++) {
        for (int lado_maior = lado_menor; lado_maior <= 6; lado_maior++) {
            monte->dados[posicao_monte].lado1 = lado_menor;
            monte->dados[posicao_monte].lado2 = lado_maior;
            posicao_monte++;
        }
    }
    monte->qtd = TOTAL_PEDRAS;

    return monte;
}

void embaralha_monte(Monte* monte) {
    if (monte == NULL) {
        return;
    }

    for (int posicao_atual = TOTAL_PEDRAS - 1; posicao_atual > 0; posicao_atual--) {
        int indice_sorteado = rand() % (posicao_atual + 1);
        Pedra pedra_temporaria = monte->dados[posicao_atual];
        monte->dados[posicao_atual] = monte->dados[indice_sorteado];
        monte->dados[indice_sorteado] = pedra_temporaria;
    }
}

int distribui_pedras(Monte* monte, Mao* maos[4]) {
    if (monte == NULL || monte->qtd < TOTAL_PEDRAS || maos == NULL) {
        return 0;
    }

    for (int indice_jogador = 0; indice_jogador < 4; indice_jogador++) {
        Mao* mao_atual = maos[indice_jogador];
        if (mao_atual == NULL) {
            return 0;
        }

        while (*mao_atual != NULL) {
            Pedra primeira_pedra = (*mao_atual)->dado;
            remove_pedra_mao(mao_atual, primeira_pedra);
        }

        for (int indice_pedra = 0; indice_pedra < 7; indice_pedra++) {
            int posicao_no_monte = (indice_jogador * 7) + indice_pedra;
            if (!insere_pedra_mao(mao_atual, monte->dados[posicao_no_monte])) {
                return 0;
            }
        }
    }

    return 1;
}

void libera_monte(Monte* monte) {
    free(monte);
}
