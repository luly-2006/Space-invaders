#ifndef JUEGO_H_INCLUDED
#define JUEGO_H_INCLUDED

#include <SDL.h>
#include "Jugador.h"
#include "Enemigos.h"
#include "Proyectil.h"
#include "Barrera.h"
#include "Vector.h"

void reiniciar_temporizadores();
void procesar_eventos(SDL_Event*,int*,Tnave*,Tvector*);
void actualizar_nave(Tnave*);
void actualizar_enemigos(Tvector*,int*,int);
void actualizar_disparos(Tvector*);
void actualizar_colisiones(Tnave*,Tvector*,Tvector*,Tescudo*);
void generar_disparos_enemigos(Tvector*,Tvector*);
void actualizar_disparos_enemigos(Tvector*,Tvector*);
void actualizar_estado(Tnave*,Tvector*,int*);
int esperar_opcion_menu();
int esperar_opcion_final();
int avanzar_nivel(Tvector *, Tvector *, int);

#endif // JUEGO_H_INCLUDED
