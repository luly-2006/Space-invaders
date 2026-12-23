#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL.h>

#include "Jugador.h"
#include "Juego.h"
#include "Macros.h"
#include "Graficos.h"
#include "Enemigos.h"
#include "Proyectil.h"
#include "Barrera.h"

int main(int argc, char *argv[])
{
    SDL_Window *ventana;
    SDL_Renderer *renderer;
    SDL_Event evento;
    TTF_Font *fuente;
    SDL_Color color_vidas,color_puntos;

    int EstadoJuego, direccion,partida_inicializada=0,nivel;
    Tnave nave;
    Tvector enemigos;
    Tvector disparos;
    Tescudo escudos[CANT_ESCUDOS];

    char textoPuntaje[30];
    char textoVidas[30];
    char textoNivel[30];

    nivel = NIVEL_INICIAL;

    srand(time(NULL));//numeros aleatorios

    if(!graficos_init(&ventana,&renderer))
        return 1;

    if(!texto_init(&fuente))
    {
        graficos_end(ventana, renderer);
        return 1;
    }

    EstadoJuego = MENU;

    while(EstadoJuego != SALIR)
    {
        if(EstadoJuego ==  MENU)
        {
            pantalla_menu(renderer,fuente);
            EstadoJuego = esperar_opcion_menu();
        }

        if(EstadoJuego == JUGANDO)
        {
            nivel = NIVEL_INICIAL;

            inicializar_nave(&nave);


            if(!inicializar_disparo(&disparos))
            {
                printf("Error al inicializar los disparos.\n");
                EstadoJuego = SALIR;
            }
            else if(!inicializar_enemigos(&enemigos,nivel))
            {
                printf("Error al inicializar los enemigos.\n");

                vector_destroy(&disparos);
                EstadoJuego = SALIR;
            }
            else
            {
                inicializar_escudos(escudos);
                partida_inicializada = 1;
                direccion = DERECHA;
            }
            reiniciar_temporizadores();

        }
        while(EstadoJuego == JUGANDO)
        {
            procesar_eventos(&evento,&EstadoJuego,&nave,&disparos);

            if(EstadoJuego != JUGANDO)
                break;

            actualizar_nave(&nave);
            actualizar_enemigos(&enemigos,&direccion,nivel);
            actualizar_disparos_enemigos(&enemigos,&disparos);
            actualizar_disparos(&disparos);
            actualizar_colisiones(&nave,&enemigos,&disparos,escudos);
            actualizar_estado(&nave,&enemigos,&EstadoJuego);

            if(EstadoJuego != JUGANDO)
                break;

            if(!quedan_enemigos(&enemigos))
            {
                if(nivel < NIVEL_FINAL)
                {
                    nivel++;

                    if(!avanzar_nivel(&enemigos,&disparos,nivel))
                    {
                        printf("Error al actualizar nivel %d.\n",nivel);
                        EstadoJuego = SALIR;
                        break;
                    }
                    direccion = DERECHA;
                }
                else
                {
                    EstadoJuego = VICTORIA;
                    break;
                }
            }

            pantalla_clear(renderer);

            nave_draw(renderer,&nave);
            enemigos_draw(renderer,&enemigos);
            disparos_draw(renderer,&disparos);
            escudos_draw(renderer,escudos);

            sprintf(textoPuntaje,"PUNTAJE:%d",nave.puntaje);
            sprintf(textoVidas,"VIDAS:%d",nave.vida);
            sprintf(textoNivel,"NIVEL:%d",nivel);

            color_puntos.r = 0;
            color_puntos.g = 220;
            color_puntos.b = 255;
            color_puntos.a = 255;

            color_vidas.r = 80;
            color_vidas.g = 255;
            color_vidas.b = 100;
            color_vidas.a = 255;

            texto_draw_color(renderer, fuente, textoPuntaje,20, 10, color_puntos);

            texto_draw_color(renderer, fuente, textoVidas, 850, 10, color_vidas);

            texto_draw_color(renderer, fuente, textoNivel,470, 10, color_puntos);

            graficos_present(renderer);
        }

        if(partida_inicializada)
        {
            vector_destroy(&enemigos);
            vector_destroy(&disparos);
            partida_inicializada=0;
        }


        if(EstadoJuego == VICTORIA)
        {
            pantalla_victoria(renderer,fuente,nave.puntaje);
        }
        else if(EstadoJuego == DERROTA)
        {
            pantalla_derrota(renderer,fuente,nave.puntaje);
        }

        if (EstadoJuego == VICTORIA || EstadoJuego == DERROTA)
        {
            EstadoJuego = esperar_opcion_final();
        }
    }

    texto_end(fuente);
    graficos_end(ventana, renderer);

    return 0;
}
