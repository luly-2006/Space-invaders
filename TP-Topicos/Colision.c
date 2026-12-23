#include <stdio.h>
#include "Macros.h"
#include "Colision.h"
#include "Vector.h"


void colision_disparo_enemigo(Tnave*nave, Tvector* enemigos, Tvector* disparo)//Comprueba si los disparos del jugador impactan contra enemigos
{
    unsigned i=0,j;
    Tdisparo *d;
    Tenemigo *e;
    int impacto;

    if(nave == NULL || enemigos == NULL || disparo == NULL)
        return;

    while(i < vector_size(disparo))//recorremos todos los disparos
    {
        impacto=0;
        d = vector_get(disparo,i);
        //solamente los disparos del jugador pueden destruir enemigos
        if(d->origen == DISPARO_JUGADOR)
        {
            j=0;
            //buscamos si el disparo coincide con algún enemigo vivo
            while(j < vector_size(enemigos))
            {
                e = vector_get(enemigos,j);

                if(e->vivo)
                {
                    //si las coordenadas coinciden, hubo impacto
                    if(d->x == e->x && d->y == e->y)
                    {
                        e->vivo=0;//el enemigo muere por el impacto
                        sumar_puntos(nave,e->puntaje);//suma puntos
                        eliminar_disparo(disparo,i);//elimina disparo
                        impacto = 1;
                        break;//terminamos el recorrido de enemigos para este disparo
                    }
                }
                j++;
            }
        }
        //si no hubo eliminación, pasamos al siguiente disparo y si hubo eliminación, el siguiente disparo ocupa la posición i
       if(!impacto)
            i++;
    }
}

//Comprueba si algún disparo impacta contra un escudo
void colision_disparo_escudo(Tescudo* escudo,Tvector* disparo)
{
    unsigned i=0;
    int j,colision;
    Tdisparo *d;

    if(escudo == NULL || disparo == NULL)
        return;

    while(i < vector_size(disparo))
    {
        colision=0;
        d = vector_get(disparo,i);

        for(j=0;j<CANT_ESCUDOS;j++)
        {
            if(escudo_activo((escudo+j)))
            {
                //comprobamos si el punto del disparo está dentro de los límites del escudo
                if(d->x >= (escudo+j)->x && d->x <(escudo+j)->x + (escudo+j)->ancho &&
                   d->y >= (escudo+j)->y && d->y <(escudo+j)->y + (escudo+j)->alto)
                {
                    romper_escudo((escudo+j),1);
                    eliminar_disparo(disparo,i);
                    colision = 1;
                    break;
                }
            }
        }
        //si no hubo colisión, podemos avanzar al siguiente disparo.
        //si hubo eliminación, no avanzamos porque los elementos posteriores se desplazaron una posición
        if(!colision)
            i++;
    }
}

//comprueba si un disparo enemigo impacta contra la nave
void colision_disparo_nave(Tnave* nave,Tvector* disparo)
{
    unsigned i=0;
    Tdisparo *d;

    if(nave == NULL || disparo == NULL)
        return;

    while(i < vector_size(disparo))
    {
        d = vector_get(disparo,i);

        if(d->origen == DISPARO_ENEMIGO) //verificamos disparos enemigos
        {
            if(d->x == nave->x && d->y == nave->y) //comparamos pos del disparo con pos jugador
            {
                perder_vida(nave); //jugador pierde vida
                eliminar_disparo(disparo,i); //elimino disparo despues del impacto
            }
            else //no hubo colision, pasamos al siguiente disparo
            {
                i++;
            }
        }
        else
        {
            i++;
        }
    }
}
void colision_disparo_disparo(Tvector* disparos) //colisona los disparos
{
    unsigned i = 0, j;
    Tdisparo *d1,*d2;
    int impacto;

    if(disparos == NULL)
        return;

    while(i < vector_size(disparos))
    {
        impacto = 0;
        d1 = vector_get(disparos, i);
        j = i + 1;

        while(j < vector_size(disparos))
        {
            d2 = vector_get(disparos, j);

            if(d1->origen != d2->origen && d1->x == d2->x && d1->y == d2->y)
            {
                eliminar_disparo(disparos, j);
                eliminar_disparo(disparos, i);
                impacto = 1;
                break;
            }

            j++;
        }

        if(!impacto)
            i++;
    }
}

void colision_enemigo_escudo(Tvector* enemigos, Tescudo* escudo)//Comprueba si algún enemigo impacta contra una barrera.
{
    unsigned i;
    int j;
    Tenemigo *enemigo;

    if(enemigos == NULL || escudo == NULL)
        return;

    for(i = 0; i < vector_size(enemigos); i++)
    {
        enemigo = vector_get(enemigos, i);

        if(enemigo->vivo)
        {
            for(j = 0; j < CANT_ESCUDOS; j++)
            {
                if(escudo_activo(escudo + j))
                {
                    if(enemigo->x >= (escudo+j)->x && enemigo->x < (escudo+j)->x + (escudo+j)->ancho &&enemigo->y + 1 >= (escudo+j)->y)
                    {
                        romper_escudo(escudo+j, RESISTENCIA_ESCUDOS);
                    }
                }
            }
        }
    }
}
