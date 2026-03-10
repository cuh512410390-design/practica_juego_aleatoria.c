#ifndef JUEGO_H
#define JUEGO_H

#define ALTO 10
#define ANCHO 20
#define TROFEOS_PARA_GANAR 10

typedef enum
{
    ESTADO_MENU,
    ESTADO_JUGANDO,
    ESTADO_PAUSA,
    ESTADO_CONFIRMAR_MENU,
    ESTADO_INSTRUCCIONES,
    ESTADO_SALIR
} EstadoJuego;

typedef struct
{
    char mapa[ALTO][ANCHO + 1];

    int jugador_x;
    int jugador_y;

    int pasos;
    int choques;

    int trofeo_x;
    int trofeo_y;
    int trofeos_recogidos;

    int partida_activa;

    char ultima_tecla;
    char mensaje[128];

    EstadoJuego estado;

} Juego;

void juego_inicializar(Juego *j);
void juego_reiniciar_partida(Juego *j);
void juego_intentar_mover(Juego *j, int dx, int dy);
int juego_es_pared(const Juego *j, int x, int y);

#endif