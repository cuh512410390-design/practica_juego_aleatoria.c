#include "render.h"
#include "consola.h"
#include <stdio.h>

#define nombre_juego "Laberinto del CUH"

void render_menu(const Juego *j)
{
    consola_limpiar_simple();

    printf("=== %s ===\n", nombre_juego);
    printf("=== MENU PRINCIPAL ===\n");
    printf("1. Jugar\n");
    printf("2. Ver instrucciones\n");
    printf("3. Salir\n");

    printf("\nEstado: %s\n", j->mensaje);
    printf("Seleccione una opcion: ");
}

void render_pausa(const Juego *j)
{
    consola_limpiar_simple();

    printf("=== JUEGO PAUSADO ===\n");
    printf("P. Continuar\n");
    printf("M. Volver al menu principal\n");

    printf("\nEstado: %s\n", j->mensaje);
    printf("Seleccione una opcion: ");
}

void render_confirmar_menu(const Juego *j)
{
    consola_limpiar_simple();

    printf("=== CONFIRMAR SALIDA AL MENU ===\n");
    printf("Se perdera el avance actual de la partida.\n");

    printf("S. Confirmar y volver al menu\n");
    printf("N. Cancelar y seguir en pausa\n");

    printf("\nEstado: %s\n", j->mensaje);
    printf("Seleccione una opcion: ");
}

void render_instrucciones(const Juego *j)
{
    consola_limpiar_simple();

    printf("=== INSTRUCCIONES ===\n");

    printf("Movimiento:\n");
    printf("W = arriba\n");
    printf("A = izquierda\n");
    printf("S = abajo\n");
    printf("D = derecha\n");

    printf("\nP = Pausar juego\n");
    printf("Q = Salir del juego\n");

    printf("\nPresiona B para volver al menu.\n");

    printf("\nEstado: %s\n", j->mensaje);
}

void render_juego(const Juego *j)
{
    consola_limpiar_simple();

    printf("Pasos: %d | Posicion: (%d,%d) | Ultima tecla: %c | Choques: %d | Trofeos: %d/10\n",
           j->pasos,
           j->jugador_x,
           j->jugador_y,
           j->ultima_tecla,
           j->choques,
           j->trofeos_recogidos);

    printf("Estado: %s\n\n", j->mensaje);

    for (int y = 0; y < ALTO; y++)
    {
        for (int x = 0; x < ANCHO; x++)
        {
            if (x == j->jugador_x && y == j->jugador_y)
                putchar('@');

            else if (x == j->trofeo_x && y == j->trofeo_y)
                putchar('T');

            else
                putchar(j->mapa[y][x]);
        }

        putchar('\n');
    }

    puts("\nControles: W/A/S/D mover, P pausa, Q salir");
}