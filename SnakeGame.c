#include "raylib.h"
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SNAKE_LENGTH 256
#define TILE_SIZE 64

int random_between(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

Color green = {0, 255, 0, 255};
Color dark_green = {0, 150, 50, 255};
Color darker_green = {0, 100, 50, 255};
Color white = {255, 255, 255, 255};
Color red = {255, 0, 0, 255};

Vector2 spawn_food(Vector2 snake[], int snakeLength, int gridCols, int gridRows) {
    Vector2 pos;
    bool onSnake;
    do {
        onSnake = false;
        pos.x = random_between(0, gridCols - 1) * TILE_SIZE;
        pos.y = random_between(0, gridRows - 1) * TILE_SIZE;
        for (int i = 0; i < snakeLength; i++) {
            if (snake[i].x == pos.x && snake[i].y == pos.y) {
                onSnake = true;
                break;
            }
        }
    } while (onSnake);
    return pos;
}

int main(void) {
    srand((unsigned int)time(NULL));

    int s_w = 960;
    int s_h = 960;
    int gridCols = s_w / TILE_SIZE;
    int gridRows = s_h / TILE_SIZE;

    InitWindow(s_w, s_h, "Snake");
    SetTargetFPS(60);

    Texture2D snakeHead = LoadTexture("Snake.png");

    Vector2 snake[MAX_SNAKE_LENGTH];
    int snakeLength = 1;
    snake[0] = (Vector2){ (gridCols / 2) * TILE_SIZE, (gridRows / 2) * TILE_SIZE };

    Vector2 food = spawn_food(snake, snakeLength, gridCols, gridRows);

    int dirX = 1;
    int dirY = 0;
    bool canChangeDir = true;
    int score = 0;

    float moveTimer = 0.0f;
    float moveInterval = 0.15f;

    while (!WindowShouldClose()) {
        // Prevent double-turns within a single movement tick
        if (canChangeDir) {
            if (IsKeyPressed(KEY_W) && dirY == 0) { dirX = 0; dirY = -1; canChangeDir = false; }
            else if (IsKeyPressed(KEY_S) && dirY == 0) { dirX = 0; dirY = 1; canChangeDir = false; }
            else if (IsKeyPressed(KEY_A) && dirX == 0) { dirX = -1; dirY = 0; canChangeDir = false; }
            else if (IsKeyPressed(KEY_D) && dirX == 0) { dirX = 1; dirY = 0; canChangeDir = false; }
        }

        moveTimer += GetFrameTime();
        if (moveTimer >= moveInterval) {
            moveTimer = 0.0f;
            canChangeDir = true;

            for (int i = snakeLength - 1; i > 0; i--) {
                snake[i] = snake[i - 1];
            }

            snake[0].x += dirX * TILE_SIZE;
            snake[0].y += dirY * TILE_SIZE;

            // Check wall collision
            bool dead = (snake[0].x < 0 || snake[0].x >= s_w || snake[0].y < 0 || snake[0].y >= s_h);

            // Check self collision
            for (int i = 1; i < snakeLength; i++) {
                if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
                    dead = true;
                    break;
                }
            }

            if (dead) {
                snakeLength = 1;
                score = 0;
                dirX = 1;
                dirY = 0;
                snake[0] = (Vector2){ (gridCols / 2) * TILE_SIZE, (gridRows / 2) * TILE_SIZE };
                food = spawn_food(snake, snakeLength, gridCols, gridRows);
            } else if (snake[0].x == food.x && snake[0].y == food.y) {
                score++;
                if (snakeLength < MAX_SNAKE_LENGTH) {
                    snake[snakeLength] = snake[snakeLength - 1];
                    snakeLength++;
                }
                if (snakeLength < gridCols * gridRows) {
                    food = spawn_food(snake, snakeLength, gridCols, gridRows);
                }
            }
        }

        BeginDrawing();
            ClearBackground(darker_green);
            DrawRectangle(0, 0, s_w/2, s_h, dark_green);

            DrawCircle(food.x + TILE_SIZE / 2, food.y + TILE_SIZE / 2, TILE_SIZE / 2.0f, RED);

            for (int i = 1; i < snakeLength; i++) {
                DrawRectangle(snake[i].x, snake[i].y, TILE_SIZE, TILE_SIZE, green);
            }

            DrawTextureEx(snakeHead, snake[0], 0, 2, white);
            DrawText(TextFormat("Score: %i", score), s_w / 2 - 80, 30, 40, WHITE);
        EndDrawing();
    }

    UnloadTexture(snakeHead);
    CloseWindow();
    return 0;
}
