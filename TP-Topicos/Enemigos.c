#include "Enemigos.h"
#include "Macros.h"

int inicializar_enemigos(Tvector* enemigos, int nivel)
{
    int fila, columna, cant,filas,columnas;
    Tenemigo enemigo;

    if(enemigos == NULL)
        return 0;

    switch(nivel)
    {
        case 1:
            filas = FILAS_NIVEL_1;
            columnas = COLUM_NIVEL_1;
            break;
        case 2:
            filas = FILAS_NIVEL_2;
            columnas = COLUM_NIVEL_2;
            break;
        case 3:
            filas = FILAS_NIVEL_3;
            columnas = COLUM_NIVEL_3;
            break;
        default:
            return 0;
    }
    cant = filas * columnas;


    if(!vector_init(enemigos,sizeof(Tenemigo),cant))// Inicializamos el vector para almacenar Tenemigo. */
    {
        return 0;
    }

    for(fila=0; fila < filas; fila++)// Recorremos filas y columnas de enemigos.
    {
       for(columna=0; columna < columnas; columna++)
       {
           //Calculamos la posición inicial del enemigo.
           enemigo.x = 5+columna*3;
           enemigo.y = 2+fila*2;

           enemigo.tipo = (fila%3)+1; //El tipo depende de la fila.
           enemigo.vivo = 1;

           switch(enemigo.tipo)//Asignamos el puntaje según el tipo.
           {
                case 1:
                    enemigo.puntaje = PUNTOS_TIPO_1;
                    break;

                case 2:
                    enemigo.puntaje = PUNTOS_TIPO_2;
                    break;
                case 3:
                    enemigo.puntaje = PUNTOS_TIPO_3;
                    break;
           }
           // Agregamos el enemigo al vector.
           if(!vector_pushback(enemigos,&enemigo))
           {
               vector_destroy(enemigos);
               return 0;
           }
       }
    }
    return 1;
}

//Mueve horizontalmente la formación de enemigos. Si llega a un borde, cambia de dirección y baja una fila.
void mover_enemigos(Tvector* enemigos, int* direccion)
{
    unsigned i;
    Tenemigo *enemigo;
    int cambio_direccion=0;

    for(i=0;i<vector_size(enemigos);i++) // Primero verificamos si algún enemigo vivo llegó a un borde.
    {
        enemigo = vector_get(enemigos,i);

        if(enemigo->vivo)
        {
            if(enemigo->x <= 0 && *direccion == IZQUIERDA)
            {
                cambio_direccion = 1;
            }
            if(enemigo->x >= COLUM_TABLERO -1 && *direccion == DERECHA)
            {
                cambio_direccion = 1;
            }
        }
    }

    if(cambio_direccion) // Si se llegó al borde, invertimos la dirección y bajamos.
    {
        *direccion *= -1;

        for(i=0;i<vector_size(enemigos);i++) //si se detecto el borde, bajamos los enemigos vivos
        {
            enemigo = vector_get(enemigos,i);

            if(enemigo->vivo)
            {
                enemigo->y++;
            }
        }
    }

    for(i=0;i<vector_size(enemigos);i++) //movemos horizontalmente a todos los enemigos vivos.
    {
        enemigo = vector_get(enemigos,i);
        if(enemigo->vivo)
        {
            enemigo->x += *direccion;
        }
    }
}

//Devuelve 1 si todavía queda al menos un enemigo vivo.
int quedan_enemigos(Tvector* enemigos)
{
    unsigned i;
    Tenemigo *enemigo;

    for(i=0;i<vector_size(enemigos);i++)
    {
        enemigo = vector_get(enemigos,i);

        if(enemigo->vivo) //hay alguno vivo
        {
            return 1;
        }
    }
    return 0; //no hay vivos
}

// Comprueba si algún enemigo vivo llegó a la zona inferior.
int enemigos_llegaron_al_limite(Tvector*  enemigos)
{
    unsigned i;
    Tenemigo *enemigo;

    for(i=0; i<vector_size(enemigos); i++)
    {
        enemigo = vector_get(enemigos,i);

        if(enemigo->vivo)
        {
            if(enemigo->y >= FILAS_TABLERO -2) //-2 para no chocar la nave
            {
                return 1;
            }
        }
    }

    return 0;
}
