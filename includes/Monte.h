#ifndef MONTE_H
#define MONTE_H

#include "Domino.h"
#include "includes/Mao.h"

typedef struct{
    Pedra dados [TOTAL_PEDRAS];
}Monte;

Monte* cria_monte_completo();
void embaralha_monte(Monte* mt);
int distribui_pedras(Monte* mt, Mao* maos[4]);

#endif