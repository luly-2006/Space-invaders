#include <stdlib.h>
#include <stdio.h>
#include "Macros.h"
#include "Juego.h"
#include "Colision.h"
#include "Jugador.h"

static unsigned ultimomov_nave = 0;
static unsigned ultimomov_enemigos = 0;
static unsigned ultimomov_disparos = 0;
static unsigned ultimodisp_enemigos = 0;

void reiniciar_temporizadores()
{
    ultimomov_nave = 0;
    ultimomov_enemigos = 0;
    ultimomov_disparos = 0;
    ultimodisp_enemigos = 0;

}

void procesar_eventos(SDL_Event* evento, int* EstadoJuego,Tnave* nave,Tvector* disparos)
{
    while(SDL_PollEvent(evento))//obtiene los eventos(teclas) que ocurrieron
    {
        if(evento->type == SDL_QUIT) //cerrar la ventana/juego
        {
            *EstadoJuego = SALIR;
            return;
        }

        if(evento->type == SDL_KEYDOWN)
        {
            if(evento->key.keysym.sym == SDLK_ESCAPE)
            {
                *EstadoJuego = SALIR;
                return;
            }
            if(evento->key.keysym.sym == SDLK_p)
            {
                activar_escudo(nave);
            }

            if(evento->key.keysym.sym == SDLK_SPACE && evento->key.repeat == 0)//si se presiona "espacio" de forma no mantenida, se crea el disparo
            {
                if(!agregar_disparo(disparos,nave->x,nave->y-1,ARRIBA,DISPARO_JUGADOR))
                {
                    printf("Error al generar disparo del jugador.\n");
                }
            }

        }
    }
}

void actualizar_nave(Tnave* nave)
{
    unsigned tiempoactual;//guarda el tiempo
    const unsigned char *teclas;

    tiempoactual = SDL_GetTicks();//devuelve tiempo en ticks desde que se inicio sdl

    if(tiempoactual - ultimomov_nave < 150)//retraso de 150 ticks
        return;

    teclas=SDL_GetKeyboardState(NULL);//obtenemos el estado actual del teclado

    if(teclas[SDL_SCANCODE_LEFT] || teclas[SDL_SCANCODE_A])
    {
        mover_nave(nave,IZQUIERDA);
        ultimomov_nave = tiempoactual;//actualiza tiempo
    }
    if(teclas[SDL_SCANCODE_RIGHT] || teclas[SDL_SCANCODE_D])
    {
        mover_nave(nave,DERECHA);
        ultimomov_nave = tiempoactual;//actualiza tiempo
    }
}

void actualizar_enemigos(Tvector* enemigos,int* direccion, int nivel)
{
    unsigned tiempoactual,retraso;

    tiempoactual = SDL_GetTicks();

    switch(nivel)
    {
        case 1:
            retraso = 400;
            break;
        case 2:
            retraso = 300;
            break;
        case 3:
            retraso = 200;
            break;
        default:
            retraso = 400;
            break;
    }

    if(tiempoactual - ultimomov_enemigos < retraso)//retraso de "retraso" ticks
        return;

    mover_enemigos(enemigos,direccion);
    ultimomov_enemigos = tiempoactual;
}

void actualizar_disparos(Tvector* disparos)
{
    unsigned tiempoactual;
    tiempoactual = SDL_GetTicks();

    if(tiempoactual - ultimomov_disparos < 70)//retraso de 70 ticks
        return;

    mover_disparos(disparos);
    ultimomov_disparos = tiempoactual;
}

void actualizar_colisiones(Tnave* nave, Tvector* enemigos, Tvector* disparos, Tescudo* escudo)
{
    colision_disparo_disparo(disparos);
    colision_disparo_enemigo(nave,enemigos,disparos);
    colision_disparo_escudo(escudo,disparos);
    colision_enemigo_escudo(enemigos, escudo);
    colision_disparo_nave(nave,disparos);
}

void generar_disparos_enemigos(Tvector* enemigos,Tvector* disparos)
{
    unsigned i;
    Tenemigo *enemigo;
    for(i=0; i<vector_size(enemigos); i++)//busca el primer enemigo vivo
    {
        enemigo = vector_get(enemigos,i);

        if(enemigo->vivo)//crear un disparo abajo del enemigo
        {
            if(rand()%100 < 2) //genera posibilidades de disparar para cada enemigo
            {
                if(!agregar_disparo(disparos,enemigo->x,enemigo->y+1,ABAJO,DISPARO_ENEMIGO))
                {
                    printf("Error al generar disparo enemigo.\n");
                }
            }

        }
    }
}

void actualizar_disparos_enemigos(Tvector* enemigos, Tvector* disparos)
{
    unsigned tiempoactual;
    tiempoactual = SDL_GetTicks();

    if(tiempoactual - ultimodisp_enemigos < 300)//retraso de 300 ticks
        return;

    generar_disparos_enemigos(enemigos,disparos);
    ultimodisp_enemigos = tiempoactual;
}

void actualizar_estado(Tnave* nave, Tvector* enemigos, int* estadoJuego)
{
    if(nave->vida <= 0)//si el jugador pierde las vidas, se termina
    {
        *estadoJuego = DERROTA;
        return;
    }

    if(enemigos_llegaron_al_limite(enemigos))//si los enemigos lo alcanzan, pierde
    {
        *estadoJuego = DERROTA;
        return;
    }
}

int esperar_opcion_menu()
{
    SDL_Event evento;

    while(SDL_WaitEvent(&evento))
    {
        if(evento.type == SDL_QUIT)
            return SALIR;

        if(evento.type == SDL_KEYDOWN)
        {
            if(evento.key.keysym.sym == SDLK_RETURN)
                return JUGANDO;

            if(evento.key.keysym.sym == SDLK_ESCAPE)
                return SALIR;
        }
    }
    return SALIR;
}

int esperar_opcion_final()
{
    SDL_Event evento;

    while(SDL_WaitEvent(&evento))
    {
        if(evento.type == SDL_QUIT)
            return SALIR;

        if(evento.type == SDL_KEYDOWN)
        {
            if(evento.key.keysym.sym == SDLK_RETURN)
                return MENU;

            if(evento.key.keysym.sym == SDLK_ESCAPE)
                return SALIR;
        }
    }
    return SALIR;
}

static void vaciar_disparos(Tvector *disparos)//elimina disparos de a 1 sin destruir el vector, ni liberar lla memoria del mismo
{
    while(vector_size(disparos) > 0)
    {
        vector_remove_at(disparos,0);
    }
}

int avanzar_nivel(Tvector *enemigos, Tvector *disparos, int nivel)
{
    if(enemigos == NULL || disparos == NULL)
        return 0;

    vector_destroy(enemigos);//elimina los enemigos del nivel anterior

    if(!inicializar_enemigos(enemigos,nivel))//si no se crean los enemigos rentorna 0
    {
        return 0;
    }

    vaciar_disparos(disparos);//elimina disparos del nivel anterior
    reiniciar_temporizadores();//reinicia los tiempos de  movimiento

    return 1;
}
