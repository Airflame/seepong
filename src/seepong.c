#include "seepong.h"

RECT getRect(const PLAYER *player)
{
    RECT rect = {
        .left   = (LONG)(player->x - player->width / 2),
        .top    = (LONG)(player->y - player->height / 2),
        .right  = (LONG)(player->x + player->width / 2),
        .bottom = (LONG)(player->y + player->height / 2)
    };
    return rect;
}