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

typedef enum { BEGINNER = 0, INTERMEDIATE, ADVANCED, IMPOSSIBLE } Difficulty;

typedef struct Player {
    Rectangle rec;
    Vector2 speed;
    Color color;
    int score;
} Player;

typedef struct Ball {
    Rectangle rec;
    Vector2 speed;
    bool inplay;
    Color color;
    bool going_up;
    bool collided;
} Ball;

static Player player_one = { 0 };
static Player player_two = { 0 };
static Ball ball = { 0 };
static Difficulty difficulty = { 0 };

static void init_game(void);
static void draw_game(void);
static void update_game(void);
static void draw_update_game(void);
static bool game_over = false;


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
    difficulty = BEGINNER;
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
    player_one.speed.x = 4;
    player_one.speed.y = 4;
    player_one.color = RAYWHITE;

    player_two.rec.x = 750;
    player_two.rec.y = 205;
    player_two.rec.width = 5;
    player_two.rec.height = 40;
    player_two.color = MAROON;

    ball.rec.x = 60;
    ball.rec.y = 225;
    ball.rec.width = 8;
    ball.rec.height = 8;
    ball.going_up = false;
    ball.collided = false;
    ball.inplay = false;
    ball.color = LIME;
}

void draw_game(void) {
    BeginDrawing();

        ClearBackground(BLACK);

        if (!game_over) {
            // Draw court - DrawLine(int startPosX, int startPosY, int endPosX, int endPosY, Color Color);
            DrawLine(NORTH_LINE_STARTPOS_X, NORTH_LINE_Y, NORTH_LINE_ENDPOS_X, NORTH_LINE_Y, RAYWHITE);
            DrawLine(SOUTH_LINE_STARTPOS_X, SOUTH_LINE_Y, SOUTH_LINE_ENDPOS_X, SOUTH_LINE_Y, RAYWHITE);
            DrawLine(EAST_LINE_X, EAST_LINE_STARTPOS_Y, EAST_LINE_X, EAST_LINE_ENDPOS_Y, RAYWHITE);
            DrawLine(WEST_LINE_X, WEST_LINE_STARTPOS_Y, WEST_LINE_X, WEST_LINE_ENDPOS_Y, RAYWHITE);
            DrawLine(HALFWAY_LINE_X, HALFWAY_LINE_STARTPOS_Y, HALFWAY_LINE_X, HALFWAY_LINE_ENDPOS_Y, RAYWHITE);
            DrawRectangleRec(player_one.rec, player_one.color);
            DrawRectangleRec(player_two.rec, player_two.color);
            DrawRectangleRec(ball.rec, ball.color);
            DrawText(TextFormat("%i", player_one.score), 370, 20, 40, GRAY);
            DrawText(TextFormat("%i", player_two.score), 410, 20, 40, GRAY);
        } else {
            if (player_one.score > player_two.score) {
                if (difficulty == IMPOSSIBLE) {
                    DrawText(TextFormat("%s", "Congratulations, you beat the game! Press [ENTER] to play again."), 10, 20, 25, GREEN);
                } else {
                    DrawText(TextFormat("%s", "Congratulations, you win! Press [ENTER] to play the next level."), 10, 20, 25, GREEN);
                }
            } else {
                DrawText(TextFormat("%s", "Uh oh, you lose. Press [ENTER] to play again"), 10, 20, 25, RED);
            }
        }

    EndDrawing();
}

void update_game(void) {
    if (!game_over) {
        switch (difficulty) {
            case BEGINNER: {
                DrawText(TextFormat("%s", "Level: Beginner"), 20, 20, 25, GRAY);
                player_two.speed.x = 2;
                player_two.speed.y = 2;
                ball.speed.x = 3;
                ball.speed.y = 3;
                if (player_one.score == 3) {
                    player_one.score = 0;
                    player_two.score = 0;
                    difficulty = INTERMEDIATE;
                }
            } break;
            case INTERMEDIATE: {
                DrawText(TextFormat("%s", "Level: Intermediate"), 20, 20, 25, GRAY);
                player_two.speed.x = 3;
                player_two.speed.y = 3;
                ball.speed.x = 4;
                ball.speed.y = 4;
                if (player_one.score == 3) {
                    player_one.score = 0;
                    player_two.score = 0;
                    difficulty = ADVANCED;
                }
            } break;
            case ADVANCED: {
                DrawText(TextFormat("%s", "Level: Advanced"), 20, 20, 25, GRAY);
                player_two.speed.x = 4;
                player_two.speed.y = 4;
                ball.speed.x = 5;
                ball.speed.y = 5;
                if (player_one.score == 3) {
                    player_one.score = 0;
                    player_two.score = 0;
                    difficulty = IMPOSSIBLE;
                }
            } break;
            case IMPOSSIBLE: {
                DrawText(TextFormat("%s", "Level: Impossible"), 20, 20, 25, RED);
                player_two.speed.x = 5;
                player_two.speed.y = 5;
                ball.speed.x = 5;
                ball.speed.y = 5;
                if (player_one.score == 3 || player_two.score == 3) {
                    game_over = true;
                    difficulty = BEGINNER;
                }
            } break;
            default: break;
        }
        if (IsKeyDown(KEY_UP) && ball.inplay == true) player_one.rec.y -= player_one.speed.y;
        if (IsKeyDown(KEY_DOWN)  && ball.inplay == true) player_one.rec.y += player_one.speed.y;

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

        // Player one press spacebar to start game
        if (ball.inplay == false) {
            if (IsKeyPressed(KEY_SPACE)) {
                ball.rec.y -= ball.speed.y;
                ball.rec.x += ball.speed.x;
                ball.inplay = true;
                ball.going_up = true;
            }
        }

        if (ball.inplay == true) {
            // If ball hits top of court, reverse direction
            if (ball.rec.y <= NORTH_LINE_Y && ball.going_up == true) {
                ball.rec.y = NORTH_LINE_Y - 1;
                ball.going_up = false;
            }
            if (ball.rec.y >= (SOUTH_LINE_Y - ball.rec.height) && ball.going_up == false) {
                ball.rec.y = SOUTH_LINE_Y - ball.rec.height;
                ball.going_up = true;
            }
            if (ball.going_up == true) ball.rec.y -= ball.speed.y;
            if (ball.going_up == false) ball.rec.y += ball.speed.y;
            if (ball.collided == false) {
                ball.rec.x += ball.speed.x;
            } else {
                ball.rec.x -= ball.speed.x;
            }

            if (CheckCollisionRecs(player_one.rec, ball.rec)) ball.collided = false;
            if (CheckCollisionRecs(player_two.rec, ball.rec)) ball.collided = true;

            if (ball.rec.x >= EAST_LINE_X) {
                player_one.score += 1;
                init_game();
            }
            if (ball.rec.x <= WEST_LINE_X) {
                player_two.score += 1;
                init_game();
            }
            if (player_two.score == 3) {
                game_over = true;
                difficulty = BEGINNER;
            }
        }
    } else {
        if (IsKeyPressed(KEY_ENTER))
        {
            init_game();
            player_one.score = 0;
            player_two.score = 0;
            game_over = false;
        }
    }
}

void draw_update_game(void) {
    draw_game();
    update_game();
}
