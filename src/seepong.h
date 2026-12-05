#ifndef SEEPONG_SEEPONG_H
#define SEEPONG_SEEPONG_H

#define PLAYER_WIDTH  20
#define PLAYER_HEIGHT 150

#include <windows.h>

typedef struct PLAYER {
    double x;
    double y;
    double width;
    double height;
} PLAYER;

RECT getRect(const PLAYER *player);

#endif //SEEPONG_SEEPONG_H
