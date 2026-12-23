#include <stdio.h>
#include "Graficos.h"
#include "Macros.h"

//inicializa el sist grafico de sdl

int graficos_init(SDL_Window **ventana, SDL_Renderer **renderer)
{
    if(ventana == NULL || renderer == NULL)//evitamos acceder a punteros inexistentes
        return 0;

    *ventana = NULL;//dejamos ambos punteros en null
    *renderer = NULL;

    if(SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Error al inicializar SDL: %s\n",SDL_GetError());
        return 0;
    }
    //Creamos la ventana
    //SDL_WINDOWPOS_CENTERED: SDL decide una pos centrada para la ventana
    //ALTO Y ANCHO: tam de la ventana
    //SDL_WINDOW_SHOWN: ventana visible
    *ventana = SDL_CreateWindow("Space Invaders",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,ANCHO_VENTANA,ALTO_VENTANA,SDL_WINDOW_SHOWN);
    if(*ventana == NULL)
    {
        printf("Error al crear la ventana: %s\n",SDL_GetError());
        SDL_Quit();//como ya estaba inicializado, lo cerramos
        return 0;
    }
    //creamos el renderer->dibuja sobre la ventana
    *renderer = SDL_CreateRenderer(*ventana,-1,SDL_RENDERER_ACCELERATED);
    //verificar
    if(*renderer == NULL)
    {
        printf("Error al crear el renderer: %s\n",SDL_GetError());
        SDL_DestroyWindow(*ventana);
        SDL_Quit();//como ya estaba inicializado, lo cerramos
        return 0;
    }

    return 1;
}

//limpiar pantalla y color del fondo
void pantalla_clear(SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer,0,0,0,255);//color negro

    SDL_RenderClear(renderer);//limpia pantalla
}

//dibuja la nave
void nave_draw(SDL_Renderer* renderer,Tnave* nave)
{
    SDL_Rect rect;
    //pos logica a pixel
    rect.x = nave->x*TAM_CELDA;
    rect.y = nave->y*TAM_CELDA;

    //la nave ocupa una celda del tablero
    rect.w = TAM_CELDA;
    rect.h = TAM_CELDA;
    //color de la nave
    SDL_SetRenderDrawColor(renderer,0,255,0,255);
    //dibuja el rectangulo de la nave
    SDL_RenderFillRect(renderer,&rect);
}
//dibujar enemigos
void enemigos_draw(SDL_Renderer* renderer, Tvector* enemies)
{
    unsigned i;
    Tenemigo *enemigo;
    SDL_Rect rect;

    for(i = 0;i < vector_size(enemies);i++)
    {
        enemigo = vector_get(enemies,i);//devuelve la direccion del enemigo en i

        if(enemigo->vivo)
        {
            rect.x = enemigo->x*TAM_CELDA;
            rect.y = enemigo->y*TAM_CELDA;
            rect.w = TAM_CELDA;
            rect.h = TAM_CELDA;
            SDL_SetRenderDrawColor(renderer,255,255,255,255);
            SDL_RenderFillRect(renderer,&rect);
        }
    }
}
//dibuja disparos
void disparos_draw(SDL_Renderer* renderer, Tvector* disparos)
{
    unsigned i;
    Tdisparo *shoot;
    SDL_Rect rect;
    for(i = 0;i < vector_size(disparos);i++)
    {
        shoot = vector_get(disparos,i);//devuelve la direccion del enemigo en i

        if(shoot->activo)
        {
            rect.x = shoot->x*TAM_CELDA;
            rect.y = shoot->y*TAM_CELDA;
            rect.w = TAM_CELDA/4;//achicamos porque es un disparo
            rect.h = TAM_CELDA/2;
            SDL_SetRenderDrawColor(renderer,255,255,255,255);
            SDL_RenderFillRect(renderer,&rect);
        }
    }
}

void escudos_draw(SDL_Renderer* renderer, Tescudo* escudos)
{
    int i;
    SDL_Rect rect;

    for(i=0;i<CANT_ESCUDOS;i++)
    {
        if(escudo_activo((escudos+i)))
        {
            rect.x = (escudos+i)->x*TAM_CELDA;
            rect.y = (escudos+i)->y*TAM_CELDA;
            rect.w = (escudos+i)->ancho*TAM_CELDA;//el escudo puede ocupar varias celdas
            rect.h = (escudos+i)->alto*TAM_CELDA;
            SDL_SetRenderDrawColor(renderer,255,255,255,255);
            SDL_RenderFillRect(renderer,&rect);
        }
    }
}

void graficos_present(SDL_Renderer* renderer)
{
    SDL_RenderPresent(renderer);//lo dibujado pasa a la ventana
}

void graficos_end(SDL_Window* ventana,SDL_Renderer* renderer)
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(ventana);
    SDL_Quit();
}

int texto_init(TTF_Font **fuente)
{
    if(fuente == NULL)
        return 0;

    *fuente = NULL;

    if(TTF_Init() != 0) //inicializa sdl_ttf(motor de fuentes)
    {
        printf("Error al inicializar SDL_ttf: %s\n",TTF_GetError());
        return 0;
    }
    *fuente = TTF_OpenFont("PixelOperatorSC-Bold.ttf",24);//abre nuestar fuente con tam 24

    if(*fuente == NULL)
    {
        printf("Error al cargar la fuente: %s\n",TTF_GetError());
        TTF_Quit();
        return 0;
    }
    return 1;
}

void texto_draw_color(SDL_Renderer *renderer,TTF_Font *fuente,const char *texto,int x,int y,SDL_Color color)
{
    SDL_Surface *superficie;
    SDL_Texture *textura;
    SDL_Rect destino;

    superficie = TTF_RenderText_Blended(fuente, texto, color);

    if(superficie == NULL)
        return;

    textura = SDL_CreateTextureFromSurface(renderer, superficie);

    SDL_FreeSurface(superficie);

    if(textura == NULL)
        return;

    destino.x = x;
    destino.y = y;

    SDL_QueryTexture(textura, NULL, NULL,&destino.w, &destino.h);

    SDL_RenderCopy(renderer, textura, NULL, &destino);

    SDL_DestroyTexture(textura);
}
void texto_draw_centrado(SDL_Renderer *renderer, TTF_Font *fuente, const char *texto, int y, SDL_Color color)
{
    int ancho, alto, x;

    if(TTF_SizeText(fuente, texto, &ancho, &alto) != 0)
        return;

    x = (ANCHO_VENTANA - ancho) / 2;
    texto_draw_color(renderer, fuente, texto , x, y, color);

}

void texto_end(TTF_Font *fuente)
{
    TTF_CloseFont(fuente); //libera fuente
    TTF_Quit();//finaliza sdl_ttf)
}

void pantalla_victoria(SDL_Renderer *renderer, TTF_Font *fuente,int puntaje)
{
    char textoPuntaje[30];
    SDL_Color verde;
    SDL_Color blanco;

    verde.r = 80;
    verde.g = 255;
    verde.b = 100;
    verde.a = 255;

    blanco.r = 255;
    blanco.g = 255;
    blanco.b = 255;
    blanco.a = 255;

    pantalla_clear(renderer);

    sprintf(textoPuntaje, "PUNTAJE: %d", puntaje);

    texto_draw_centrado(renderer, fuente,"VICTORIA", 190, verde);

    texto_draw_centrado(renderer, fuente,textoPuntaje, 290, blanco);

    texto_draw_centrado(renderer, fuente,"ENTER - MENU", 390, blanco);

    texto_draw_centrado(renderer, fuente,"ESC - SALIR", 440, blanco);

    graficos_present(renderer);
}

void pantalla_derrota(SDL_Renderer *renderer,TTF_Font *fuente,int puntaje)
{
    char textoPuntaje[30];
    SDL_Color rojo;
    SDL_Color blanco;

    rojo.r = 255;
    rojo.g = 70;
    rojo.b = 70;
    rojo.a = 255;

    blanco.r = 255;
    blanco.g = 255;
    blanco.b = 255;
    blanco.a = 255;

    pantalla_clear(renderer);

    sprintf(textoPuntaje, "PUNTAJE: %d", puntaje);

    texto_draw_centrado(renderer, fuente, "DERROTA", 190, rojo);

    texto_draw_centrado(renderer, fuente, textoPuntaje, 290, blanco);

    texto_draw_centrado(renderer, fuente, "ENTER - MENU", 390, blanco);

    texto_draw_centrado(renderer, fuente, "ESC - SALIR", 440, blanco);

    graficos_present(renderer);
}

void pantalla_menu(SDL_Renderer *renderer, TTF_Font *fuente)
{
    SDL_Color celeste;
    SDL_Color blanco;
    SDL_Color verde;

    //Colores del menu
    celeste.r = 0;
    celeste.g = 220;
    celeste.b = 255;
    celeste.a = 255;

    blanco.r = 255;
    blanco.g = 255;
    blanco.b = 255;
    blanco.a = 255;

    verde.r = 80;
    verde.g = 255;
    verde.b = 100;
    verde.a = 255;

    //Limpiamos la pantalla
    pantalla_clear(renderer);

    // Titulo y opciones centrados
    texto_draw_centrado(renderer, fuente,"SPACE INVADERS", 180, celeste);

    texto_draw_centrado(renderer, fuente,"ENTER - JUGAR", 300, blanco);

    texto_draw_centrado(renderer, fuente,"ESC - SALIR", 360, verde);

    graficos_present(renderer);
}
