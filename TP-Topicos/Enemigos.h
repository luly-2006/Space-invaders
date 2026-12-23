#ifndef ENEMIGOS_H_INCLUDED
#define ENEMIGOS_H_INCLUDED
#include "Macros.h"
#include "Vector.h"
#include <stdlib.h>

typedef struct
{
    int x;
    int y;
    int vivo;
    int tipo;
    int puntaje;
}Tenemigo;

int inicializar_enemigos(Tvector*, int);
void mover_enemigos(Tvector*, int*);
int quedan_enemigos(Tvector*);
int enemigos_llegaron_al_limite(Tvector*);
#endif // ENEMIGOS_H_INCLUDED
