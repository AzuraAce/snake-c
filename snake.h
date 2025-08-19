#ifndef SNAKE_H
#define SNAKE_H

typedef struct pos {
    int x;
    int y;
} Pos;

typedef struct snake {
    Pos* body;
    int length;
} Snake;

#endif
