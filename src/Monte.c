#include "includes/Monte.h"

Monte* cria_monte_completo() {
    Monte* mt = malloc(sizeof(Monte));
    if (!mt) return NULL;

    int k = 0;
    for (int i = 0; i <= 6; i++) {
        for (int j = i; j <= 6; j++) {
            mt->dados[k].lado1 = i;
            mt->dados[k].lado2 = j;
            k++;
        }
    }

    return mt;
}

void embaralha_monte(Monte* mt) {
    if (!mt) return;

    for (int i = TOTAL_PEDRAS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Pedra temp = mt->dados[i];
        mt->dados[i] = mt->dados[j];
        mt->dados[j] = temp;
    }
}

int distribui_pedras(Monte* mt, Mao* maos[4]){
    if(!mt || !maos) return 0;

    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 7; j++){
            insere_pedra_mao(maos[i], mt->dados[i * 7 + j]);
        }
    }

    return 1;
}