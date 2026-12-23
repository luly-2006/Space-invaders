# Space-invaders

Videojuego inspirado en el clásico **Space Invaders**, desarrollado en lenguaje C como Trabajo Práctico de la materia **Tópicos de Programación** de Ingeniería en Informática.

El objetivo es controlar una nave espacial, eliminar oleadas de enemigos y superar tres niveles de dificultad progresiva.

## Características

- Tres niveles con dificultad progresiva.
- Movimiento horizontal de la nave.
- Sistema de disparos del jugador y los enemigos.
- Enemigos con movimiento en formación.
- Detección y resolución de colisiones.
- Cuatro barreras defensivas.
- Escudo personal.
- Sistema de vidas y puntuación.
- Pantallas de victoria y derrota.

## Controles

| Tecla | Acción |
|---|---|
| `A` / `←` | Mover a la izquierda |
| `D` / `→` | Mover a la derecha |
| `ESPACIO` | Disparar |
| `P` | Activar escudo |
| `ENTER` | Iniciar partida |
| `ESC` | Salir |

## Niveles

| Nivel | Enemigos | Intervalo de movimiento |
|:---:|:---:|:---:|
| 1 | 24 | 400 ms |
| 2 | 32 | 300 ms |
| 3 | 36 | 200 ms |

## Tecnologías

- **C:** lenguaje de programación.
- **SDL2:** gráficos, ventanas y eventos.
- **SDL_ttf:** representación de texto.
- **GCC / MinGW:** compilador.
- **Code::Blocks:** entorno de desarrollo.

## Conceptos aplicados

- Programación modular.
- Estructuras y punteros.
- Tipos de Datos Abstractos (TDA).
- Vectores y memoria dinámica.
- Manejo de eventos.
- Colisiones y lógica de videojuegos.

## Ejecución

**Windows:**
1. Clonar o descargar el repositorio.
2. Abrir la carpeta `bin/Debug/`.
3. Ejecutar `TP-Topicos.exe`.

También se puede abrir `TP-Topicos.cbp` desde Code::Blocks para compilar el proyecto.

---

**Proyecto académico — Tópicos de Programación**  
Ingeniería en Informática | C | SDL2
