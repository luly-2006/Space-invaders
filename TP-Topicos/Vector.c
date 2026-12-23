#include <stdlib.h>
#include <string.h>
#include "Vector.h"

//Inicializa un vector dinámico
//tam = tamaño de cada elemento en bytes
//ce = cantidad inicial de elementos que puede almacenar
int vector_init(Tvector* self, unsigned tam, unsigned ce)
{
    //verificamos que el vector exista y que los tamaños sean válidos
    if(self == NULL || tam == 0 || ce == 0)
        return 0;
    //reservamos memoria para "ce" elementos de tamaño "tam"
    if(ce > (unsigned)-1 / tam)
        return 0;

    self->vec = NULL;
    self->ce = 0;
    self->ce_us = 0;
    self->tam = 0;

    self->vec = malloc(ce*tam);

    if(self->vec == NULL) //Si malloc falla, no podemos inicializar el vector
        return 0;

    self->ce = ce; //capacidad total
    self->ce_us = 0; //al principio no hay elementos utilizados
    self->tam = tam;  //tamaño de cada elemento

    return 1;
}

//agrega un elemento al final del vector
int vector_pushback(Tvector* self, void* elem)
{
    void *destino;
    void *nuevo;
    unsigned nuevo_ce;

    if(self == NULL || elem == NULL)
    {
        return 0;
    }

    if(self->ce_us == self->ce) //si el vector está lleno, duplicamos su capacidad
    {
        if(self->ce > (unsigned)-1/2)//evita que la duplicacion de la capacidad desborde
        {
            return 0;
        }
        nuevo_ce = self->ce*2;

        if(nuevo_ce > (unsigned)-1 / self->tam)//evita que el tamaño total en bytes desborde
        {
            return 0;
        }

        nuevo = realloc(self->vec,nuevo_ce*self->tam); //realloc intenta ampliar la memoria existente

        if(nuevo == NULL) //si no pudo ampliar la memoria, no agregamos el elemento
        {
            return 0;
        }

        self->vec = nuevo;
        self->ce = nuevo_ce;
    }
    //calculamos dónde comienza la próxima posición libre, se usa char* porque permite avanzar de a bytes
    destino = (char*)self->vec + self->ce_us*self->tam;

    memcpy(destino,elem,self->tam); //copiamos los bytes del elemento recibido al vector

    self->ce_us++; //ahora hay un elemento más utilizado

    return 1;
}

//obtiene la dirección del elemento ubicado en 'pos'
void* vector_get(Tvector* self, unsigned pos)
{
    if(self == NULL || pos >= self->ce_us) //si el vector no existe o la posición está fuera de los elementos utilizados, devolvemos NULL
        return NULL;

    return (char*)self->vec + pos*self->tam; //ccalculamos la dirección del elemento solicitado.
}

//elimina un elemento del vector
int vector_remove_at(Tvector* self, unsigned pos)
{
    void *destino;
    void *origen;
    unsigned cant_mover;

    if(self == NULL || pos >= self->ce_us) //verificamos que la posición exista
    {
        return 0;
    }

    cant_mover = self->ce_us - pos - 1; //cantidad de elementos que están después del eliminado

    if(cant_mover > 0)
    {
        destino = (char*)self->vec + pos*self->tam; //"destino" es la posición que quedo libre
        origen = (char*)self->vec + (pos+1)*self->tam; //"origen" es el elemento siguiente
        memmove(destino,origen,cant_mover * self->tam); //Movemos todos los elementos posteriores una posición hacia atras
    }

    self->ce_us--; //la capacidad no cambia, solamente disminuye la cantidad utilizada
    return 1;
}

unsigned vector_size(const Tvector* self)//devuelve la cantidad de elementos actualmente utilizados
{
    if(self == NULL)
    {
        return 0;
    }
    return self->ce_us;
}

void vector_destroy (Tvector* self) //libera toda la memoria reservada por el vector
{
    if(self == NULL)
    {
        return;
    }
    //dejamos el vector en un estado vacio
    free(self->vec);
    self->vec = NULL;
    self->ce = 0;
    self->ce_us = 0;
    self->tam = 0;
}
