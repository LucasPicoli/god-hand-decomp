/* include/godhand/cOmb3.h - cOmb3, a cOmBase object that walks a list of
 * path nodes.
 *
 * The class name is retail's: SetPointTbl__5cOmb3P4cVecUs (0x1B5180) writes
 * nodes and nodeNum, SetNextPoint__5cOmb3Us (0x1B5190) writes node, and the
 * type-info string "5cOmb3" is at 0x428828. The field names are ours. The path walk
 * (func_001B51B0) steps the position toward nodes[node] by speed each frame;
 * the spinning-blade step at 0x1B4528 ramps the speed up to speedMax, grows
 * its child body, waits, then shrinks it and slows back down.
 *
 * The record is 0x970 bytes: the allocation is _MemoryAlloc(0x970) at
 * 0x3163A4, cleared by memset(..., 0x970). Unknown spans stay unkNNN.
 */
#ifndef GODHAND_COMB3_H
#define GODHAND_COMB3_H

#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cDamageGive.h"
#include "godhand/cCollisionScroll.h"

#define PATH_REVERSE 0                  /* pathFlags bit: walking the nodes backward */
#define PATH_LOOP    1                  /* pathFlags bit: turn around at either end */

typedef struct cOmb3 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    int pathFlags;                      /* 0x600 bits PATH_* (and with -2 at 0x1B5398) */
    cVec *nodes;                        /* 0x604 */
    unsigned short nodeNum;             /* 0x608 */
    unsigned short node;                /* 0x60A the node it walks to */
    float speedMax;                     /* 0x60C top speed; a node within it counts as reached */
    float speed;                        /* 0x610 distance walked per frame */
    float accel;                        /* 0x614 speed gained per frame while speeding up */
    float decel;                        /* 0x618 speed lost per frame while slowing down */
    float unk61C;                       /* 0x61C */
    int unk620;                         /* 0x620 */
    float unk624;                       /* 0x624 */
    float unk628;                       /* 0x628 */
    float unk62C;                       /* 0x62C */
    int unk630;                         /* 0x630 */
    float waitBase;                     /* 0x634 frames to wait at full size, before the random part */
    float wait;                         /* 0x638 frames left at full size */
    char unk63C[0x648 - 0x63C];
    int se;                             /* 0x648 handle of the running sound */
    cCollisionScrollSolid *coll;        /* 0x64C scroll-collision box on part 0 */
    cDamageTake *take;                  /* 0x650 */
    cDamageGive *hitA;                  /* 0x654 damage gives, active only at full size */
    cDamageGive *hitB;                  /* 0x658 */
    char unk65C[0x970 - 0x65C];
} cOmb3;

typedef char cOmb3_hitA_check[((int)&((cOmb3 *)0)->hitA == 0x654) ? 1 : -1];
typedef char cOmb3_size_check[(sizeof(cOmb3) == 0x970) ? 1 : -1];

/* Takes the node table and its length. */
void cOmb3_SetPointTbl(cOmb3 *self, cVec *tbl, unsigned short num);
/* Makes node n the next node, if n is below nodeNum. */
void cOmb3_SetNextPoint(cOmb3 *self, unsigned short n);
/* Steps toward the current node; returns 1 when it reached it. */
int func_001B51B0(cOmb3 *self);
/* The spinning blade's phase step (see func_001B4528's comment). */
void func_001B4528(cOmb3 *self);

#endif
