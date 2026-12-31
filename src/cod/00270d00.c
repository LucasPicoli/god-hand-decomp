#include "godhand/cEm00.h"
#include "godhand/player.h"

__attribute__((section(".text.func_00270D00")))
int func_00270D00(cEm00 *self)
{
    cGameObj *pl = Getplayer();
    float d;
    float t;

    switch (self->emNo) {
    case 0x20B:
    case 0x221:
    case 0x242:
        return 0;
    }
    d = pl->pos->y - self->pos->y;
    if (d < 0.0f) {
        t = -d;
    } else {
        t = d;
    }
    d = t;
    if (d > 0.1f) {
        return 0;
    }
    return 1;
}
