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

typedef struct Player {
    Rectangle rec;
    Vector2 speed;
    Color color;
} Player;

typedef struct Ball {
    Rectangle rec;
    Vector2 speed;
    bool inplay;
    Color color;
} Ball;

static Player player_one = { 0 };
static Player player_two = { 0 };
static Ball ball = { 0 };

static void init_game(void);
static void draw_game(void);
static void update_game(void);
static void draw_update_game(void);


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
    init_game();

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())
    {
        draw_update_game();
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();
    //--------------------------------------------------------------------------------------

    return 0;
}

void init_game(void) {
    player_one.rec.x = 50;
    player_one.rec.y = 205;
    player_one.rec.width = 5;
    player_one.rec.height = 40;
    player_one.speed.x = 5;
    player_one.speed.y = 5;
    player_one.color = RAYWHITE;

    player_two.rec.x = 750;
    player_two.rec.y = 205;
    player_two.rec.width = 5;
    player_two.rec.height = 40;
    player_two.speed.x = 5;
    player_two.speed.y = 5;
    player_two.color = MAROON;

    ball.rec.x = 60;
    ball.rec.y = 225;
    ball.rec.width = 8;
    ball.rec.height = 8;
    ball.speed.x = 15;
    ball.speed.y = 15;
    ball.inplay = false;
    ball.color = LIME;

}

void draw_game(void) {
    BeginDrawing();

        ClearBackground(BLACK);

        // Draw court - DrawLine(int startPosX, int startPosY, int endPosX, int endPosY, Color Color);
        DrawLine(NORTH_LINE_STARTPOS_X, NORTH_LINE_Y, NORTH_LINE_ENDPOS_X, NORTH_LINE_Y, RAYWHITE);
        DrawLine(SOUTH_LINE_STARTPOS_X, SOUTH_LINE_Y, SOUTH_LINE_ENDPOS_X, SOUTH_LINE_Y, RAYWHITE);
        DrawLine(EAST_LINE_X, EAST_LINE_STARTPOS_Y, EAST_LINE_X, EAST_LINE_ENDPOS_Y, RAYWHITE);
        DrawLine(WEST_LINE_X, WEST_LINE_STARTPOS_Y, WEST_LINE_X, WEST_LINE_ENDPOS_Y, RAYWHITE);
        DrawLine(HALFWAY_LINE_X, HALFWAY_LINE_STARTPOS_Y, HALFWAY_LINE_X, HALFWAY_LINE_ENDPOS_Y, RAYWHITE);
        DrawRectangleRec(player_one.rec, player_one.color);
        DrawRectangleRec(player_two.rec, player_two.color);
        DrawRectangleRec(ball.rec, ball.color);

    EndDrawing();
}

void update_game(void) {
    if (IsKeyDown(KEY_UP)) player_one.rec.y -= player_one.speed.y;
    if (IsKeyDown(KEY_DOWN)) player_one.rec.y += player_one.speed.y;

    if (player_one.rec.y <= NORTH_LINE_Y) player_one.rec.y = NORTH_LINE_Y - 1;
    if (player_one.rec.y >= SOUTH_LINE_Y - player_one.rec.height) {
        player_one.rec.y = SOUTH_LINE_Y - player_one.rec.height;
    }

    if (player_two.rec.y < ball.rec.y) player_two.rec.y += player_two.speed.y;
    if (player_two.rec.y > ball.rec.y) player_two.rec.y -= player_two.speed.y;

    if (player_two.rec.y <= NORTH_LINE_Y) player_two.rec.y = NORTH_LINE_Y - 1;
    if (player_two.rec.y >= SOUTH_LINE_Y - player_two.rec.height) {
        player_two.rec.y = SOUTH_LINE_Y - player_two.rec.height;
    }
}

void draw_update_game(void) {
    draw_game();
    update_game();
}
