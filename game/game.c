/*
 * File: game.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-06
 * 
 */
#include <stdio.h>
#include "sol/sol.h"

int main()
{
    SolCore core = {0};
    Core_Init(&core, 800, 600, 1.0 / 240.0, 1.0 / 60.0);

    while (Core_Run(&core))
    {
    }
    return 0;
}