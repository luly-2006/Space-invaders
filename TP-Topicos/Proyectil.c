#include <stdlib.h>
#include "Proyectil.h"
#include "Macros.h"

// Inicializa el vector de proyectiles con una capacidad inicial.
int inicializar_disparo(Tvector *disparos)
{
    if(disparos == NULL)
        return 0;

    return vector_init(disparos,sizeof(Tdisparo),CAPACIDAD_INICIAL);
}

//Crea un proyectil y lo agrega al final del vector.
int agregar_disparo(Tvector* disparos, int x, int y, int direccion, int origen)
{
    Tdisparo disparo;
    //Cargamos todos los datos del nuevo proyectil.
    disparo.x = x;
    disparo.y = y;
    disparo.direccion = direccion;
    disparo.origen = origen;
    disparo.activo = 1;
    //El TDA Vector se encarga de copiarlo a su memoria.
    return vector_pushback(disparos,&disparo);
}

//Actualiza la posición de todos los proyectiles. Los que salen del tablero son eliminados.
void mover_disparos(Tvector* disparos)
{
    unsigned i=0;
    Tdisparo *disparo;

    while(i < vector_size(disparos))//actualiza coordenadas
    {
        disparo = vector_get(disparos,i);
        //Movemos el proyectil en su dirección.
        if(disparo->activo)
        {
            disparo->y += disparo->direccion;
        }
        //Si salió del tablero, lo eliminamos.
        if(disparo->y < 0 || disparo->y >= FILAS_TABLERO)
        {
            vector_remove_at(disparos,i); //No aumentamos i porque el siguiente elemento ahora ocupa la posición actual.
        }
        else
        {
            i++;
        }
    }
}

//Elimina un proyectil ubicado en una posición determinada.
void eliminar_disparo(Tvector* disparos, int posicion)
{
    if(posicion < 0)
        return;
    vector_remove_at(disparos,posicion);
}
