#include "Domino.h"

//No da lista circular RodaJogadores.
typedef struct No{
    Jogador dado;
    No* prox;
}No;

typedef No* Roda;

Roda* cria_roda();
int insere_na_roda(Roda* r, int codigoJogador);