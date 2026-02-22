#ifndef INITIAL
#define INITIAL

#include <stdbool.h>

#define RECTANGLE_WIDTH 20
#define RECTANGLE_HEIGHT 20

typedef struct {
    int x;
    int y;
    bool alive;
    Color color;
    int age;
} ConwayRectangle;

#endif
