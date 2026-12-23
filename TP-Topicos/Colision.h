#ifndef COLISION_H_INCLUDED
#define COLISION_H_INCLUDED
#include "Macros.h"
#include "Enemigos.h"
#include "Proyectil.h"
#include "Barrera.h"
#include "Jugador.h"

void colision_disparo_enemigo(Tnave*,Tvector*,Tvector*);//nave,disparos,enemigos
void colision_disparo_escudo(Tescudo*,Tvector*);
void colision_disparo_nave(Tnave*,Tvector*);
void colision_disparo_disparo(Tvector*);
void colision_enemigo_escudo(Tvector*, Tescudo*);

#endif // COLISION_H_INCLUDED
