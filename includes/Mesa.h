#include "Domino.h"

//No da lista duplamente encadeada Mesa;
typedef struct No{
    Pedra dado;
    No* prox, *ant;
}No;

typedef No* Mesa;