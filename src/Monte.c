#include "includes/Monte.h"
#include "includes/Mao.h"
#include <time.h>

void embaralha_monte(Monte* mt){
    for(int i = 0; i < TOTAL_PEDRAS; i++){
        (*mt).dados[i].lado1 = rand() % 7;
        (*mt).dados[i].lado2 = rand() % 7;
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