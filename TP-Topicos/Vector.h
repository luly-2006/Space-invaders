#ifndef VECTOR_H_INCLUDED
#define VECTOR_H_INCLUDED

typedef struct
{
    void* vec;
    unsigned ce;       // Capacidad total del vector
    unsigned ce_us;    // Cantidad de elementos utilizados
    unsigned tam;      // Tamaño en bytes de cada elemento
} Tvector;


int vector_init(Tvector*, unsigned, unsigned);//inicializa el vector dinamico
int vector_pushback(Tvector*, void*);//agrega un elemento al final del vector
void* vector_get(Tvector*, unsigned);//devuelve la dirección del elemento indicado
int vector_remove_at(Tvector*, unsigned);//elimina el elemento ubicado en la posición indicada
unsigned vector_size(const Tvector*);//devuelve la cantidad de elementos utilizados
void vector_destroy(Tvector*);//libera la memoria reservada por el vector

#endif
