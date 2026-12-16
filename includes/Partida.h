#ifndef PARTIDA_H
#define PARTIDA_H

#include "Domino.h"
#include "RodaJogadores.h"
#include "ArvoreJogadores.h"
#include "Mao.h"
#include "Mesa.h" 

int joga_partida(Roda* roda, ArvJogador* jogadores, Mao* maos[4], Mesa* mesa);
int jogo_fechado(Roda* roda, Mao* maos[4], Mesa* mesa);
int joga_partida_passo_a_passo(Roda* roda, ArvJogador* jogadores, Mao* maos[4], Mesa* mesa);

#endif