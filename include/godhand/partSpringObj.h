/* include/godhand/partSpringObj.h - a cOmBase object that keeps the inverse of its matrix
 * (func_001A6F00) and damps the z movement of parts 1 to 31 (func_001A6FB0). The name is
 * ours. */
#ifndef GODHAND_PARTSPRINGOBJ_H
#define GODHAND_PARTSPRINGOBJ_H

#include "godhand/cOmBase.h"

typedef struct PartSpringObj {
    cOmBase base;
    char unk5E0[0x600 - 0x5E0];
    float invMtx[16];                   /* 0x600 inverse of base.mtx (func_001A6F00) */
    float velZ[32];                     /* 0x640 per part */
    char unk6C0[0x4];
    float prevZ[32];                    /* 0x6C4 per part */
    char unk744[0x4];
    unsigned char unk748[32];           /* 0x748 1 to 31 cleared per part found, 0 set to 1 */
    unsigned char unk768;               /* 0x768 func_001A6FB0 sets it to 1 */
} PartSpringObj;

typedef char PartSpringObj_chk_invMtx[((int)&((PartSpringObj *)0)->invMtx == 0x600) ? 1 : -1];
typedef char PartSpringObj_chk_velZ[((int)&((PartSpringObj *)0)->velZ == 0x640) ? 1 : -1];
typedef char PartSpringObj_chk_prevZ[((int)&((PartSpringObj *)0)->prevZ == 0x6C4) ? 1 : -1];
typedef char PartSpringObj_chk_unk748[((int)&((PartSpringObj *)0)->unk748 == 0x748) ? 1 : -1];
typedef char PartSpringObj_chk_unk768[((int)&((PartSpringObj *)0)->unk768 == 0x768) ? 1 : -1];

/* For each of parts 1 to 31 that exists, move its anchor's z (see 001a6fb0.c). */
void func_001A6FB0(PartSpringObj *self);

#endif /* GODHAND_PARTSPRINGOBJ_H */
