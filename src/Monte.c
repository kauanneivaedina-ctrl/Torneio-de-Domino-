#include "includes/Monte.h"
#include <time.h>

void embaralha_monte(Monte* mt) {
    if (!mt) return;

    int k = 0;
    for (int i = 0; i <= 6; i++) {
        for (int j = i; j <= 6; j++) {
            mt->dados[k].lado1 = i;
            mt->dados[k].lado2 = j;
            k++;
        }
    }

    for (int i = TOTAL_PEDRAS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Pedra temp = mt->dados[i];
        mt->dados[i] = mt->dados[j];
        mt->dados[j] = temp;
    }
}

Monte* cria_monte_completo(){
    srand(time(NULL));

    Monte* mt = malloc(sizeof(Monte));
    if(!mt) return NULL;

    embaralha_monte(mt);

    return mt;
}

int distribui_pedras(Monte* mt, Mao* maos[4]){
    if(!mt || !maos) return 0;

    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 7; j++){
            insere_pedra_mao(maos[i], mt->dados[i]);
        }
    }

    return 1;
}