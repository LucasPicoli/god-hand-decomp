/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 matched TU. */
#include "godhand/vu0.h"
#include "godhand/cCoreSave.h"
#include "godhand/globals.h"
#include "godhand/cSpline.h"
#include "godhand/cSubScrMap.h"
#include "godhand/cMessDrawFontCode.h"

extern void func_001645E0(void *a0);
extern void Set_Field_0_4_8_1646B0(void *a0, void *a1, void *a2, int a3);
extern unsigned char *D_00586B28;

static __inline__ int MakeId(unsigned short h)
{
    if ((h >> 8) != 0) {
        return ((h >> 8) << 4) + ((h & 0xFF) + 0x2013);
    }
    return 0x20A3;
}

__attribute__((section(".text.func_00162C98")))
void func_00162C98(cSubScrMap *self)
{
    int id;
    unsigned int i;
    float v[4] __attribute__((aligned(16)));
    float t[4] __attribute__((aligned(16)));

    func_001645E0(self);
    if (*(int *)D_00586B28 & 1) {
        id = MakeId(*(unsigned short *)(D_00586B28 + 8));
    } else {
        id = MakeId(D_00583EEC);
    }
    if ((unsigned int)id >= 0x20A4) {
        id = 0x20A3;
    }
    /* (char *): cMessage has no member here, so the field is written by raw offset */
    *(unsigned short *)((char *)D_003C23A4 + 0xBEE) = id;
    self->ent[25]->msg = 0x2022;
    self->ent[26]->msg = 0x2022;
    self->stage = 1;
    while (self->stage < 8
           && cCoreSave_ckClearStage(&D_00569B70,
                                    (unsigned short)self->stage) != 0) {
        self->stage = self->stage + 1;
    }
    self->stage = self->stage - 1;

    for (i = 1; i < 9; i++) {
        self->ent[i + 8]->flags |= IDENT_FLAG_NO_DRAW;
        if (i >= (unsigned int)self->stage) {
            continue;
        }
        switch (i - 1) {
        case 0:
            self->ent[1]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[9]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 1:
            self->ent[2]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[10]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 2:
            self->ent[3]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[11]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 3:
            self->ent[4]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[12]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 4:
            self->ent[5]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[13]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[6]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 5:
            self->ent[7]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[14]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 6:
            self->ent[8]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[15]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 7:
            self->ent[16]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        }
    }

    Set_Field_0_4_8_1646B0(D_00567D70, D_00567D80, D_00567E80, 0x10);
    switch (self->stage) {
    case 0:
        Set_Field_0_4_8_1646B0(D_00567D70, D_00567D80, D_00567E80, 0x10);
        self->curveFrom = D_003BD9A8[1];
        self->curveTo = D_003BD9A8[1];
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        Set_Field_0_4_8_1646B0(D_00567D70, D_00567D80, D_00567E80, 0x10);
        self->curveFrom = D_003BD9A8[self->stage];
        self->curveTo = D_003BD9A8[self->stage + 1];
        break;
    case 5:
        Set_Field_0_4_8_1646B0(D_00567D70, D_00567D80, D_00567E80, 0x10);
        self->curveFrom = D_003BD9A8[self->stage];
        self->curveTo = D_003BD9A8[self->stage + 2];
        break;
    case 6:
    case 7:
        Set_Field_0_4_8_1646B0(D_00567D70, D_00567D80, D_00567E80, 0x10);
        self->curveFrom = D_003BD9A8[self->stage + 1];
        self->curveTo = D_003BD9A8[self->stage + 2];
        break;
    case 8:
        Set_Field_0_4_8_1646B0(D_00567D70, D_00567D80, D_00567E80, 0x10);
        self->curveFrom = D_003BD9A8[self->stage + 1];
        self->curveTo = D_003BD9A8[self->stage + 1];
        break;
    }

    VU0_SQC2_VF0(v, 0);
    /* casts: t holds a cVec, D_00567D70 the curve Set_Field_0_4_8_1646B0 fills */
    func_001646C0((cVec *)t, (cHermiteCurve *)D_00567D70, self->curveFrom);
    if (v != t) {
        v[0] = t[0];
        v[1] = t[1];
        v[2] = t[2];
    }
    self->ent[0]->posX = v[0];
    self->ent[0]->posY = v[1] - 16.0f;
}
