#ifndef MONTE_H
#define MONTE_H

#include "Domino.h"
#include "Mao.h"

typedef struct {
    int qtd;
    Pedra dados[TOTAL_PEDRAS];
} Monte;

Monte* cria_monte_completo();
void embaralha_monte(Monte* mt);
int distribui_pedras(Monte* mt, Mao* maos[4]);
void libera_monte(Monte* mt);

#endif
