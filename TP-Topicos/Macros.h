#ifndef MACROS_H_INCLUDED
#define MACROS_H_INCLUDED
//Estados del juego
#define JUGANDO 0
#define VICTORIA 1
#define DERROTA 2
#define SALIR 3
#define MENU 4
//Dimensiones del tablero
#define FILAS_TABLERO 20
#define COLUM_TABLERO 33
#define TAM_CELDA 32
#define ANCHO_VENTANA 1056
#define ALTO_VENTANA 640
//Niveles
#define NIVEL_INICIAL 1
#define NIVEL_FINAL 3
//Vidas del jugador
#define VIDAS 3
//Enemigos por nivel
#define FILAS_NIVEL_1 3
#define COLUM_NIVEL_1 8

#define FILAS_NIVEL_2 4
#define COLUM_NIVEL_2 8

#define FILAS_NIVEL_3 4
#define COLUM_NIVEL_3 9
//Barreras
#define CANT_ESCUDOS 4
#define RESISTENCIA_ESCUDOS 3
#define ANCHO_ESCUDO 5
#define ALTO_ESCUDO 2
//Direcciones
#define IZQUIERDA -1
#define DERECHA 1
#define ARRIBA -1//Como usamos SDL sube para abajo en los ejes
#define ABAJO 1
//Puntajes de enemigos
#define PUNTOS_TIPO_1 10
#define PUNTOS_TIPO_2 20
#define PUNTOS_TIPO_3 30
//disparos
#define CAPACIDAD_INICIAL 4
#define DISPARO_JUGADOR 1
#define DISPARO_ENEMIGO 2
#endif // MACROS_H_INCLUDED
