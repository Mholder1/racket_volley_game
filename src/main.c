#include "raylib.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    const int north_line_startpos_x = 10;
    const int north_line_endpos_x = 790;
    const int north_line_y = 5;

    const int south_line_startpos_x = 10;
    const int south_line_endpos_x = 790;
    const int south_line_y = 440;

    const int west_line_startpos_y = 5;
    const int west_line_endpos_y = 440;
    const int west_line_x = 10;

    const int east_line_startpos_y = 5;
    const int east_line_endpos_y = 440;
    const int east_line_x = 790;

    const int halfway_line_startpos_y = 5;
    const int halfway_line_endpos_y = 440;
    const int halfway_line_x = 400;

    InitWindow(screenWidth, screenHeight, "Racket Game");

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())
    {
        BeginDrawing();

            ClearBackground(BLACK);

			// Draw court - DrawLine(int startPosX, int startPosY, int endPosX, int endPosY, Color Color);
            DrawLine(north_line_startpos_x, north_line_y, north_line_endpos_x, north_line_y, RAYWHITE);
            DrawLine(south_line_startpos_x, south_line_y, south_line_endpos_x, south_line_y, RAYWHITE);
            DrawLine(east_line_x, east_line_startpos_y, east_line_x, east_line_endpos_y, RAYWHITE);
            DrawLine(west_line_x, west_line_startpos_y, west_line_x, west_line_endpos_y, RAYWHITE);
            DrawLine(halfway_line_x, halfway_line_startpos_y, halfway_line_x, halfway_line_endpos_y, RAYWHITE);


        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();
    //--------------------------------------------------------------------------------------

    return 0;
}
