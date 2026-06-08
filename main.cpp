#include"raylib.h"
#include"simulation.hpp"
#include<iostream>

int main()
{
    SetRandomSeed(time(NULL));
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1000, 700, "Get shortest path");
    MaximizeWindow();
    SetTargetFPS(35);

    Simulation simulation = Simulation();

    while(!WindowShouldClose())
    {
        BeginDrawing();
            simulation.draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}