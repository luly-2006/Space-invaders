#ifndef BARRERA_H_INCLUDED
#define BARRERA_H_INCLUDED
#include "Macros.h"

typedef struct
{
    int x;
    int y;
    int alto;
    int ancho;
    int vida;
}Tescudo;

void inicializar_escudos(Tescudo*);
void romper_escudo(Tescudo*,int);
int escudo_activo(Tescudo*);

#endif // BARRERA_H_INCLUDED
