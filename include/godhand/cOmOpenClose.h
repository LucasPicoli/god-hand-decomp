/* include/godhand/cOmOpenClose.h - a gimmick that attacks with motions from
 * its pack, and opens and closes.
 *
 * cOmOpenClose is our name; retail's class name isn't known. Its mode table
 * D_00427C68 holds func_001AB168 (the attack, mode 1, 0x427C74) and
 * func_001AB730 (open and close, mode 3, 0x427C84). The field names are
 * ours. Only the fields those two functions use are named; the record's size
 * isn't checked here.
 */
#ifndef GODHAND_COMOPENCLOSE_H
#define GODHAND_COMOPENCLOSE_H

#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cDamageGive.h"

#define OPENCLOSE_NO_CHANCE 0x20000000  /* flags: cOmBase_rollChance doesn't roll (00139910.c tests it as CHANCE_OFF) */
#define OPENCLOSE_OPENING   0x40000000  /* flags: set while the open motion plays, and once the attack's wind-up count runs out */

/* One attack's volume entry: its flags are at 0x8, bit 0 on while the
 * attack's damage is live. */
typedef struct cOmOpenCloseVol {
    char unk00[0x8];
    int flags;                          /* 0x08 */
} cOmOpenCloseVol;

typedef struct cOmOpenClose {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x604 - 0x5E0];
    cDamageUnit *unk604;                /* 0x604 on from the attack's middle or last motion */
    cDamageGive *give;                  /* 0x608 */
    cOmOpenCloseVol *vol[3];            /* 0x60C one per attack (base.stepArg) */
    char unk618[0x61C - 0x618];
    int attackGiveId;                   /* 0x61C id of the volume the attack flashes */
    int giveId;                         /* 0x620 id of the volume to flash when it opens */
    char unk624[0x9A0 - 0x624];
    void *unk9A0;                       /* 0x9A0 the cOmOpenClosePair driving it, 0 when none */
    char unk9A4[0x9D0 - 0x9A4];
    int flags;                          /* 0x9D0 OPENCLOSE_* */
    int timer;                          /* 0x9D4 set when a mode ends: 30 once closed, 60 after the attack */
    int unk9D8;                         /* 0x9D8 frames of the attack's middle motion left */
    int unk9DC;                         /* 0x9DC the attack's wind-up count */
    char unk9E0[0x9E8 - 0x9E0];
    int unk9E8;                         /* 0x9E8 frames into the attack's last motion */
} cOmOpenClose;

/* The object that drives a pair of cOmOpenClose members, turning to the player and picking which
 * one attacks (func_001ADDF8, table D_00427F48). Our name. */
typedef struct cOmOpenClosePair {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    int flags;                          /* 0x600 */
    cOmOpenClose *member[2];            /* 0x604 */
    unsigned char unk60C;               /* 0x60C cleared every update (0x1ADE94) */
    char unk60D[3];
    int cur;                            /* 0x610 the member picked */
    float playerDistSq;                 /* 0x614 */
    float memberDistSq[2];              /* 0x618 */
    int se;                             /* 0x620 sound handle */
} cOmOpenClosePair;

/* 1 when both members are gone or flagged 0x80000000, or either is opening (001ae630.c). */
int func_001AE630(char *o);
/* 0, 1 or 2 by the pair's playerDistSq: up to 200, up to 320, past it (001ae700.c). */
int func_001AE700(void *a0);
void func_001ADDF8(cOmOpenClosePair *self);

/* The angle func_001ADDF8 adds to the pair's heading each frame in step 4 (0.104719758). */
extern float D_00428018;

#endif
