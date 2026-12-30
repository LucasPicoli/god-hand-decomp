#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"

__attribute__((section(".text.func_002DB7E0")))
int func_002DB7E0(void *pos)
{
    cGameObj *pl = Getplayer();
    float d = capVu0MagnitudeSqXZ(&pl->pos->x, pos);
    float a;
    float t;

    if (d > 2.0f) {
        return 0;
    }
    if (d < 0.5f) {
        return 1;
    }
    a = Turn_dest(&pl->pos->x, pl->rot.y, pos, 3.1415927f);
    if (a < 0.0f) {
        t = -a;
    } else {
        t = a;
    }
    a = t;
    return a < 0.2617994f;
}
