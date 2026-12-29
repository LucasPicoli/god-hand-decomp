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

/* This node's view of its spawn record (espSpawn): the bytes its settings come from. */
typedef struct Esp02Rec {
    char unk000[0x13C];
    float unk13C;                       /* 0x13C */
    float unk140;                       /* 0x140 */
    char unk144[0x16C - 0x144];
    unsigned int unk16C;                /* 0x16C */
    unsigned int unk170;                /* 0x170 */
    unsigned char unk174;               /* 0x174 */
    char unk175[0x18C - 0x175];
    signed char unk18C;                 /* 0x18C */
    unsigned char unk18D;               /* 0x18D */
    signed char unk18E;                 /* 0x18E */
    unsigned char unk18F;               /* 0x18F */
    unsigned char unk190;               /* 0x190 */
    unsigned char unk191;               /* 0x191 */
    unsigned char unk192;               /* 0x192 */
    char unk193[0x293 - 0x193];
    unsigned char unk293;               /* 0x293 */
} Esp02Rec;

/* The node: EspAnim and its own fields. "esp02" is the name its messages print. */
typedef struct Esp02Node {
    EspAnim anim;                       /* 0x000 */
    char unk254[0x2B0 - 0x254];
    cVec unk2B0;                        /* 0x2B0 */
    signed char unk2C0;                 /* 0x2C0 ground effect: kind, -1 for none */
    unsigned char unk2C1;               /* 0x2C1 its number */
    signed char unk2C2;                 /* 0x2C2 wall effect: kind, -1 for none */
    unsigned char unk2C3;               /* 0x2C3 its number */
    unsigned int unk2C4;                /* 0x2C4 */
    unsigned int unk2C8;                /* 0x2C8 */
    unsigned int unk2CC;                /* 0x2CC flag bits */
    char unk2D0[4];
    unsigned char unk2D4;               /* 0x2D4 */
    unsigned char unk2D5;               /* 0x2D5 */
    unsigned char unk2D6;               /* 0x2D6 */
    unsigned char unk2D7;               /* 0x2D7 */
} Esp02Node;

/* The record is read through the pointer each time: with it held in a local the body is 147 of 148
 * instructions. */
#define ESP02_REC(node) ((Esp02Rec *)(node)->anim.data)

extern char D_0044E138[];               /* "esp02:GND EFF_NO[%d:%d] invalid " */
extern char D_0044E160[];
extern char D_0044E198[];
extern char D_0044E1B8[];
extern char D_0044E1E0[];
extern char D_0044E218[];               /* "esp02:[C6] is invalid( C6:%d )" */

/* The (int) casts on msg: func_002D9F68 takes the message as an int (espSys.h). */
__attribute__((section(".text.func_002E25B0")))
int func_002E25B0(Esp02Node *self)
{
    estHeader *est;

    self->unk2C4 = ESP02_REC(self)->unk16C;
    self->unk2C8 = ESP02_REC(self)->unk170;
    self->unk2D4 = ESP02_REC(self)->unk174;
    if (self->unk2C4 >= 3) {
        return 0;
    }
    if (self->unk2C8 >= 4) {
        return 0;
    }
    if (self->unk2D4 != 0) {
        return 0;
    }
    cVec_set4(&self->unk2B0, ESP02_REC(self)->unk13C, ESP02_REC(self)->unk140, 0.0f, 1.0f);
    VU0_VSCALE_XYZ_MEM(&self->unk2B0, 0, 0.1f);
    self->unk2C0 = ESP02_REC(self)->unk18C;
    self->unk2C1 = ESP02_REC(self)->unk18D;
    self->unk2C2 = ESP02_REC(self)->unk18E;
    self->unk2C3 = ESP02_REC(self)->unk18F;
    self->unk2D5 = ESP02_REC(self)->unk190;
    self->unk2D6 = ESP02_REC(self)->unk191;
    self->unk2D7 = ESP02_REC(self)->unk192;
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
    if (self->anim.life <= 0 && ESP02_REC(self)->unk293 == 0) {
        self->anim.life = 0xFF;
        self->unk2CC |= 4;
    }
    if (self->unk2D5 != 0) {
        self->unk2CC |= 4;
    }
    return 1;
}
