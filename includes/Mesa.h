#ifndef MESA_H
#define MESA_H

#include "Domino.h"

//No da lista duplamente encadeada Mesa;
typedef struct NoMesa{
    Pedra dado;
    struct NoMesa* prox, *ant;
}NoMesa;

typedef NoMesa* Mesa;

#endif