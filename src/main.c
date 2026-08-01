#include "raylib.h"

#define NORTH_LINE_STARTPOS_X   10
#define NORTH_LINE_ENDPOS_X     790
#define NORTH_LINE_Y            5

#define SOUTH_LINE_STARTPOS_X   10
#define SOUTH_LINE_ENDPOS_X     790
#define SOUTH_LINE_Y            440

#define WEST_LINE_STARTPOS_Y    5
#define WEST_LINE_ENDPOS_Y      440
#define WEST_LINE_X             10

#define EAST_LINE_STARTPOS_Y    5
#define EAST_LINE_ENDPOS_Y      440
#define EAST_LINE_X             790

#define HALFWAY_LINE_STARTPOS_Y 5
#define HALFWAY_LINE_ENDPOS_Y   440
#define HALFWAY_LINE_X          400

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Racket Game");

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())
    {
        BeginDrawing();

            ClearBackground(BLACK);

			// Draw court - DrawLine(int startPosX, int startPosY, int endPosX, int endPosY, Color Color);
            DrawLine(NORTH_LINE_STARTPOS_X, NORTH_LINE_Y, NORTH_LINE_ENDPOS_X, NORTH_LINE_Y, RAYWHITE);
            DrawLine(SOUTH_LINE_STARTPOS_X, SOUTH_LINE_Y, SOUTH_LINE_ENDPOS_X, SOUTH_LINE_Y, RAYWHITE);
            DrawLine(EAST_LINE_X, EAST_LINE_STARTPOS_Y, EAST_LINE_X, EAST_LINE_ENDPOS_Y, RAYWHITE);
            DrawLine(WEST_LINE_X, WEST_LINE_STARTPOS_Y, WEST_LINE_X, WEST_LINE_ENDPOS_Y, RAYWHITE);
            DrawLine(HALFWAY_LINE_X, HALFWAY_LINE_STARTPOS_Y, HALFWAY_LINE_X, HALFWAY_LINE_ENDPOS_Y, RAYWHITE);


        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();
    //--------------------------------------------------------------------------------------

    return 0;
}
