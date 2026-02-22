#include "raylib.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "raymath.h"
#include "grid.h"

#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 800

#define N (SCREEN_WIDTH)/(RECTANGLE_WIDTH)
#define M (SCREEN_HEIGHT)/(RECTANGLE_HEIGHT)

#define RATE 5

int NeighbourCount(ConwayRectangle (*grid)[M], int i, int j);

int main() {
    srand(time(NULL));

    const int FPS = 20;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Conway's Game of Life");
    SetTargetFPS(FPS);
    
    ConwayRectangle (*grid)[M] = malloc(sizeof(ConwayRectangle[N][M]));
    ConwayRectangle (*temp)[M] = malloc(sizeof(ConwayRectangle[N][M]));
    
    ConwayRectangle initial = {
        .alive = false,
        .age = 0,
        .color = WHITE,
    };

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            temp[i][j] = initial;
            grid[i][j] = initial;      
        }       
    }

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            int x = rand() % 2;
            if(x) {
                grid[i][j].alive = true;
            }
        }
    }

    while(!WindowShouldClose()) {
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                int neighbours = NeighbourCount(grid, i, j);
                
                if(grid[i][j].alive) {
                    if(neighbours == 2 || neighbours == 3) {
                        temp[i][j].alive = true;
                        temp[i][j].age = grid[i][j].age + 1;
                    } else {
                        temp[i][j].alive = false;
                        temp[i][j].age = 0;
                    }
                } else {
                    if(neighbours == 3) {
                        temp[i][j].alive = true;
                        temp[i][j].age = 0;
                    } else {
                        temp[i][j].alive = false;
                        temp[i][j].age = 0;
                    }
                }
                
                int age = temp[i][j].age;
                int G = (255 - age * RATE);
                if(G < 0) G = 0;

                temp[i][j].color = (Color){255, G, G,  255};
            }
        }

        int mousePosX = GetMouseX();
        int mousePosY = GetMouseY();

        ConwayRectangle(*x)[M] = grid;
        grid = temp;
        temp = x;
    
        BeginDrawing();
        ClearBackground(BLACK);
        
        for(int i = 0; i < SCREEN_WIDTH; i += RECTANGLE_WIDTH) {
            DrawLine(i, 0, i, SCREEN_HEIGHT, GRAY);
        }
        for(int i = 0; i < SCREEN_HEIGHT; i += RECTANGLE_HEIGHT) {
            DrawLine(0, i, SCREEN_WIDTH, i, GRAY);
        }

        for(int i = 0; i < N; i++) {
            for(int j = 0; j < M; j++) {
                if(grid[i][j].alive) {
                    DrawRectangle(i * RECTANGLE_WIDTH, j * RECTANGLE_HEIGHT, RECTANGLE_HEIGHT, RECTANGLE_WIDTH, grid[i][j].color);
                }
            }
        }
        /* DrawTextEx(GetFontDefault(), TextFormat("[%i, %i]", GetMouseX(), GetMouseY()),
                Vector2Add(GetMousePosition(), (Vector2){ -44, -24 }), 20, 2, RED);
        */
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}

// Pass grid as a pointer to not copy the whole thing
int NeighbourCount(ConwayRectangle (*grid)[M], int i, int j) {  
    int offsets[] = {-1, 0, 1};
    int count = 0;
    for(int x = 0; x < 3; x++) {
        for(int y = 0; y < 3; y++) {
            int row = offsets[x];
            int col = offsets[y];
            if(row == 0 && col == 0) continue;

            int locationX = i+row;
            int locationY = j+col;
    
            if(locationX < 0 || locationX >= N || locationY < 0 || locationY >= M) continue;
            if(grid[locationX][locationY].alive) count++;
        }
    }
    return count;
}
