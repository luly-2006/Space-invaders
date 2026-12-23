#ifndef JUGADOR_H_INCLUDED
#define JUGADOR_H_INCLUDED
#include "Macros.h"
#include <stdlib.h>
typedef struct
{
    char cod;
    int x;
    int y;
    int vida;
    int puntaje;
    int escudo_activo;
}Tnave;

void inicializar_nave(Tnave*);
void mover_nave(Tnave*,int);//nave y direccion
void perder_vida(Tnave*);
void sumar_puntos(Tnave*,int);//nave y puntos
void activar_escudo(Tnave *nave);

#endif // JUGADOR_H_INCLUDED
