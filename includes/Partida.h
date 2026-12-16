#ifndef PARTIDA_H
#define PARTIDA_H

#include "Domino.h"
#include "RodaJogadores.h"
#include "ArvoreJogadores.h"
#include "Mao.h"
#include "Mesa.h"

int joga_partida(Roda* r, ArvJogador* jogadores, Mao* maos[4], Mesa* m);
int jogo_fechado(Roda* r, Mao* maos[4], Mesa* m);
void define_modo_passo(int ativo);

#endif