#include "juego.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>

static const char *MAPA_FIJO[ALTO] = {
"####################",
"#                  #",
"#  #######         #",
"#  #     #  ####   #",
"#  # ### #     #   #",
"#    #   ####  #   #",
"# #### #      ##   #",
"#      #  ####     #",
"#  ######       #  #",
"####################"
};

int juego_es_pared(const Juego *j, int x, int y)
{
    if (x < 0 || x >= ANCHO || y < 0 || y >= ALTO)
        return 1;

    return (j->mapa[y][x] == '#');
}

static void generar_trofeo(Juego *j)
{
    int x, y;

    do
    {
        x = rand() % ANCHO;
        y = rand() % ALTO;

    } while (juego_es_pared(j, x, y) ||
             (x == j->jugador_x && y == j->jugador_y));

    j->trofeo_x = x;
    j->trofeo_y = y;
}

void juego_reiniciar_partida(Juego *j)
{
    for (int y = 0; y < ALTO; y++)
    {
        strncpy(j->mapa[y], MAPA_FIJO[y], ANCHO);
        j->mapa[y][ANCHO] = '\0';
    }

    j->jugador_x = 1;
    j->jugador_y = 1;

    j->pasos = 0;
    j->choques = 0;
    j->trofeos_recogidos = 0;

    j->partida_activa = 1;
    j->ultima_tecla = '?';

    generar_trofeo(j);

    strcpy(j->mensaje, "Partida iniciada.");
}

void juego_inicializar(Juego *j)
{
    srand(time(NULL));

    juego_reiniciar_partida(j);

    j->estado = ESTADO_MENU;
    j->partida_activa = 0;

    strcpy(j->mensaje, "Bienvenido al laberinto.");
}

void juego_intentar_mover(Juego *j, int dx, int dy)
{
    int nx = j->jugador_x + dx;
    int ny = j->jugador_y + dy;

    if (juego_es_pared(j, nx, ny))
    {
        j->choques++;
        strcpy(j->mensaje, "Has chocado contra una pared.");
        return;
    }

    j->jugador_x = nx;
    j->jugador_y = ny;

    j->pasos++;

    if (j->jugador_x == j->trofeo_x &&
        j->jugador_y == j->trofeo_y)
    {
        j->trofeos_recogidos++;

        if (j->trofeos_recogidos >= TROFEOS_PARA_GANAR)
        {
            strcpy(j->mensaje, "¡GANASTE! Recolectaste todos los trofeos.");
            j->estado = ESTADO_MENU;
            return;
        }

        generar_trofeo(j);

        strcpy(j->mensaje, "¡Trofeo recogido!");
        return;
    }

    strcpy(j->mensaje, "Movimiento realizado.");
}