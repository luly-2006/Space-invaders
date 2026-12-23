#include <stdlib.h>
#include "Barrera.h"
#include "Macros.h"

void inicializar_escudos(Tescudo *escudo)
{
    int i, separacion;

    separacion = COLUM_TABLERO / CANT_ESCUDOS; //calcula separacion entre escudos

    for(i=0;i<CANT_ESCUDOS;i++)
    {
        (escudo+i)->x = i * separacion + 1; //distribuimos las barreras horizontalmente
        (escudo+i)->y = FILAS_TABLERO - 5; // las ubicamos por encima del jugador
        (escudo+i)->ancho = ANCHO_ESCUDO;
        (escudo+i)->alto = ALTO_ESCUDO; //asignar dimensiones de escudo
        (escudo+i)->vida = RESISTENCIA_ESCUDOS; //inica con toda la resistencia
    }
}

void romper_escudo(Tescudo* escudo, int danio)
{
    if(escudo->vida > 0) //aplicamos daño si la barrera tiene resistencia
    {
        escudo->vida -= danio;
    }

    if(escudo->vida < 0) //evitamos negativos
    {
        escudo->vida = 0;
    }
}

int escudo_activo(Tescudo* escudo) //si esta activa 1, sino 0
{
    if(escudo->vida > 0)
    {
        return 1;
    }
    return 0;
}
