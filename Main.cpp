//
// Created by jxmwa on 4/2/2026.
//

#include <vector>
#include "raylib.h"

int main()
{
    InitWindow(800, 450, "raylib example - basic window");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        Vector2 v1 = { 200, 200 };
        Vector2 v2 = { 200, 300 };
        Vector2 v3 = { 300, 200 };
        Color color = RED;

        DrawTriangle(v1,v2,v3,color);


        EndDrawing();
    }

    CloseWindow();

    return 0;
}