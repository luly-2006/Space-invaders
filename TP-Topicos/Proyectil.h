#ifndef PROYECTIL_H_INCLUDED
#define PROYECTIL_H_INCLUDED
#include "Macros.h"
#include "Vector.h"
typedef struct
{
    int x;
    int y;
    int direccion;
    int origen;
    int activo;
}Tdisparo;

int inicializar_disparo(Tvector *);
int agregar_disparo(Tvector*,int,int,int,int);//x,y,direccion,origen
void mover_disparos(Tvector*);
void eliminar_disparo(Tvector*,int);//posicicion
#endif // PROYECTIL_H_INCLUDED
