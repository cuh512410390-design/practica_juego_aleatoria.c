#include "consola.h"
#include <stdio.h>
#include <stdlib.h>

void consola_limpiar_simple(void)
{
    for (int i = 0; i < 5; i++)
    {
        putchar('\n');
    }

    system("cls");
}