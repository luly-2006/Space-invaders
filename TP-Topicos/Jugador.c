#include "Macros.h"
#include "Jugador.h"

//Coloca la nave en su posición inicial y reinicia sus datos.
void inicializar_nave(Tnave* nave)
{
    if(nave == NULL)
        return;

    nave->x = COLUM_TABLERO/2;//Nave en la mitad
    nave->y = FILAS_TABLERO-1;//Nave en la ultima fila
    nave->vida = VIDAS;
    nave->puntaje = 0;
    nave->escudo_activo = 0;
}

void activar_escudo(Tnave *nave)
{
    nave->escudo_activo = 1;
}

void mover_nave(Tnave* nave,int direccion)
{
    if(nave == NULL)
        return;

    //Modificamos la posición horizontal según la dirección.
    nave->x+=direccion;

    //casos borde izq
    if(nave->x < 0)
    {
        nave->x = 0;
    }
    if(nave->x >= COLUM_TABLERO) //borde der
    {
        nave->x = COLUM_TABLERO-1;
    }
}

void perder_vida(Tnave* nave)
{
    if(nave == NULL)
        return;

    if(nave->escudo_activo)
    {
        nave->escudo_activo = 0;
        return;
    }

    if(nave->vida > 0)
        nave->vida--;
}

void sumar_puntos(Tnave* nave,int puntos)
{
    if(nave == NULL)
        return;

    nave->puntaje+=puntos;
}
