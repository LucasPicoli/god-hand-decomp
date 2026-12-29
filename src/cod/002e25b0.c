/* sn-2.95.3-136 matched TU. */
/* 0x2E25B0, 592 bytes, effects: start method of the "esp02" node (slot +0x1C of the table at
 * 0x44E238), which names a ground effect and a wall effect. Copies its settings from the spawn
 * record. Returns 0 when 0x2C4 is 3 or more, 0x2C8 is 4 or more or 0x2D4 is not 0; or, with a
 * message, when a named effect is missing or not EST data, a ground kind of -1 comes with 0x2D6
 * zero, or a wall kind of -1 with 0x2D7 zero. Otherwise returns 1: a node with no life left and
 * record byte 0x293 clear
 * first gets life 0xFF and flag 4, and a non-zero 0x2D5 also sets flag 4. */

#include "godhand/espSys.h"
#include "godhand/espSpawn.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"

/* The (int) casts on msg: func_002D9F68 takes the message as an int (espSys.h). */
__attribute__((section(".text.func_002E25B0")))
int func_002E25B0(Esp02Node *self)
{
    estHeader *est;

    self->unk2C4 = self->anim.data->ground.groundMode;
    self->unk2C8 = self->anim.data->ground.wallMode;
    self->unk2D4 = self->anim.data->ground.disabled;
    if (self->unk2C4 >= 3) {
        return 0;
    }
    if (self->unk2C8 >= 4) {
        return 0;
    }
    if (self->unk2D4 != 0) {
        return 0;
    }
    cVec_set4(&self->unk2B0, self->anim.data->ofsX, self->anim.data->ofsY, 0.0f, 1.0f);
    VU0_VSCALE_XYZ_MEM(&self->unk2B0, 0, 0.1f);
    self->unk2C0 = self->anim.data->ground.gndKind;
    self->unk2C1 = self->anim.data->ground.gndNo;
    self->unk2C2 = self->anim.data->ground.wallKind;
    self->unk2C3 = self->anim.data->ground.wallNo;
    self->unk2D5 = self->anim.data->ground.fadeInit;
    self->unk2D6 = self->anim.data->ground.c5;
    self->unk2D7 = self->anim.data->ground.c6;
    if (self->unk2C0 != -1) {
        est = func_00306030(D_007419A0, self->unk2C0, self->unk2C1 + 1);
        if (est == 0) {
            func_002D9F68(self, (int)D_0044E138, self->unk2C0, self->unk2C1); /* (int): msg */
            return 0;
        }
        if (est->magic != EST_MAGIC) {
            func_002D9F68(self, (int)D_0044E160, self->unk2C0, self->unk2C1); /* (int): msg */
            return 0;
        }
    } else if (self->unk2D6 == 0) {
        func_002D9F68(self, (int)D_0044E198, self->unk2D6); /* (int): msg */
        return 0;
    }
    if (self->unk2C2 != -1) {
        est = func_00306030(D_007419A0, self->unk2C2, self->unk2C3 + 1);
        if (est == 0) {
            func_002D9F68(self, (int)D_0044E1B8, self->unk2C2, self->unk2C3); /* (int): msg */
            return 0;
        }
        if (est->magic != EST_MAGIC) {
            func_002D9F68(self, (int)D_0044E1E0, self->unk2C2, self->unk2C3); /* (int): msg */
            return 0;
        }
    } else if (self->unk2D7 == 0) {
        func_002D9F68(self, (int)D_0044E218, self->unk2D7); /* (int): msg */
        return 0;
    }
    if (self->anim.life <= 0 && self->anim.data->unk293 == 0) {
        self->anim.life = 0xFF;
        self->unk2CC |= 4;
    }
    if (self->unk2D5 != 0) {
        self->unk2CC |= 4;
    }
    return 1;
}
