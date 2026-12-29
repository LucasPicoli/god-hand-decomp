#include "godhand/SndSlot.h"

__attribute__((section(".text.func_00376A90")))
SndSlot *func_00376A90(int id)
{
    int i;

    for (i = 0; i < SND_SLOT_NUM; i++) {
        SndSlot *p = &D_00770850[i];
        if (p->state != 0) {
            if (id == 0)
                return p;
            if (p->id == id)
                return p;
        }
    }
    return 0;
}
