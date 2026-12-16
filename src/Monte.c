#include "../includes/Monte.h"

Monte* cria_monte_completo() {
    Monte* mt = malloc(sizeof(Monte));
    if (mt == NULL) {
        return NULL;
    }

    int pos = 0;
    for (int i = 0; i <= 6; i++) {
        for (int j = i; j <= 6; j++) {
            mt->dados[pos].lado1 = i;
            mt->dados[pos].lado2 = j;
            pos++;
        }
    }
    mt->qtd = TOTAL_PEDRAS;
    return mt;
}

void embaralha_monte(Monte* mt) {
    if (mt == NULL) {
        return;
    }

    for (int i = TOTAL_PEDRAS - 1; i > 0; i--) {
        int sorteado = rand() % (i + 1);
        Pedra temp = mt->dados[i];
        mt->dados[i] = mt->dados[sorteado];
        mt->dados[sorteado] = temp;
    }
}

int distribui_pedras(Monte* mt, Mao* maos[4]) {
    if (mt == NULL || mt->qtd < TOTAL_PEDRAS || maos == NULL) {
        return 0;
    }

    for (int j = 0; j < 4; j++) {
        if (maos[j] == NULL) {
            return 0;
        }
        while (*maos[j] != NULL) {
            remove_pedra_mao(maos[j], (*maos[j])->dado);
        }
        for (int p = 0; p < 7; p++) {
            if (!insere_pedra_mao(maos[j], mt->dados[j * 7 + p])) {
                return 0;
            }
        }
    }
    return 1;
}

void libera_monte(Monte* mt) {
    free(mt);
}
