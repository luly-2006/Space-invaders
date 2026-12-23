#ifndef GRAFICOS_H_INCLUDED
#define GRAFICOS_H_INCLUDED

#include <SDL.h>
#include <SDL_ttf.h>
#include "Jugador.h"
#include "Enemigos.h"
#include "Proyectil.h"
#include "Barrera.h"
#include "Vector.h"


int graficos_init(SDL_Window**, SDL_Renderer**);
int texto_init(TTF_Font**);
void texto_draw_color(SDL_Renderer*,TTF_Font *,const char*,int,int,SDL_Color);
void texto_draw_centrado(SDL_Renderer *,TTF_Font *,const char*,int,SDL_Color);
void texto_end(TTF_Font*);
void pantalla_clear(SDL_Renderer*);
void nave_draw(SDL_Renderer*, Tnave*);
void enemigos_draw(SDL_Renderer*, Tvector*);
void disparos_draw(SDL_Renderer*, Tvector*);
void escudos_draw(SDL_Renderer*, Tescudo*);
void graficos_present(SDL_Renderer*);
void graficos_end(SDL_Window*,SDL_Renderer*);
void pantalla_victoria(SDL_Renderer*,TTF_Font*,int);
void pantalla_derrota(SDL_Renderer*,TTF_Font*,int);
void pantalla_menu(SDL_Renderer*,TTF_Font*);

#endif // GRAFICOS_H_INCLUDED
