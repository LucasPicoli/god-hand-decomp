/* include/godhand/cObjGround.h - the object with a ground effect and a wall effect and a motion
 * node that follows it: func_002E64B0 sets it up, func_002E6868 steps it. */
#ifndef GODHAND_COBJGROUND_H
#define GODHAND_COBJGROUND_H

#include "godhand/cNode.h"
#include "godhand/cObjSimple.h"
#include "godhand/cVecType.h"
#include "godhand/espSys.h"

/* cObjGround.ground bits. */
#define GROUND_ON    0x1                /* on the ground (read as a bitfield in 002e6868.c) */
#define GROUND_FADE  0x4                /* start the fade (set 0x2E66E0, cleared 0x2E6928) */

/* cObjLink.flags: a mask, and the number of a bit retail shifts down to test (0x2E6AA4). The names
 * are our guess. */
#define LINK_SCALE     0x1              /* the link's scale multiplies the node's (0x2F35B4) */
#define LINK_FADE_BIT  1                /* bit number: the link's factor multiplies the fade
                                         * (0x2E6AB4) */

/* The object a link at 0x120 points to. */
typedef struct cObjLink {
    char unk00[4];
    float scale;                        /* 0x04 multiplies the node's scale (0x2F35B4) */
    float factor;                       /* 0x08 multiplies the fade */
    cObjSimple *owner;                  /* 0x0C */
    int flags;                          /* 0x10 LINK_* */
} cObjLink;

/* Assembly. Callers that find the link's owner alive use the link only when this returns 1. */
int func_00307118(void *link);

/* 1 when a node has a link to use; a link whose owner is gone is dropped. link is the address of
 * the node's own pointer. The helper is our guess. */
static __inline__ int cObjLink_isOn(cObjLink **link)
{
    cObjLink *q = *link;

    if (q) {
        if (q->owner->objFlags >= 0) {
            if (func_00307118(q) == 1)
                return 1;
        } else {
            *link = 0;
        }
    }
    return 0;
}

/* The object: an effect node (EspAnim, espSys.h, has the shared fields). */
typedef struct cObjGround {
    cNode base;                         /* 0x000 */
    char unk0F4[0x110 - 0xF4];
    espSpawn *data;             /* 0x110 */
    char unk114[0x11C - 0x114];
    unsigned int flags;                 /* 0x11C */
    cObjLink *link;                     /* 0x120 0 when none */
    float vel[3];                       /* 0x124 vel, accel, rotSpeed, effKind and effNo
                                         * are EspAnim's (espSys.h) */
    char unk130[4];
    float accel[3];                     /* 0x134 */
    char unk140[0x178 - 0x140];
    float rotSpeed[3];                  /* 0x178 */
    char unk184[4];
    float color[4];                     /* 0x188 copied to the motion node's tint */
    char unk198[0x238 - 0x198];
    short life;                         /* 0x238 in frames, EspAnim.life (0x2FD0BC) */
    short effKind;                      /* 0x23A */
    unsigned short effNo;               /* 0x23C */
    char unk23E[0x24C - 0x23E];
    unsigned char fadeLen;              /* 0x24C */
    unsigned char fadePos;              /* 0x24D */
    char unk24E[0x2B0 - 0x24E];
    cObjSimple *mot;                    /* 0x2B0 motion node, 0 when none */
    int modelNo;                        /* 0x2B4 */
    char unk2B8[0x2C0 - 0x2B8];
    cVec ofs;                           /* 0x2C0 */
    signed char gndKind;                /* 0x2D0 -1 or the ground effect kind */
    unsigned char gndNo;                /* 0x2D1 */
    signed char wallKind;               /* 0x2D2 -1 or the wall effect kind */
    unsigned char wallNo;               /* 0x2D3 */
    unsigned int groundMode;            /* 0x2D4 */
    unsigned int wallMode;              /* 0x2D8 */
    unsigned int ground;                /* 0x2DC GROUND_* */
    char unk2E0[0x2E4 - 0x2E0];
    unsigned char disabled;             /* 0x2E4 */
    unsigned char fadeInit;             /* 0x2E5 fade length, 0 for the default */
    unsigned char c5;                   /* 0x2E6 */
    unsigned char c6;                   /* 0x2E7 */
    float f2E8;                         /* 0x2E8 */
} cObjGround;

#define COBJGROUND_OFS(f) ((int)&((cObjGround *)0)->f)
typedef char cObjGround_chk_link[COBJGROUND_OFS(link) == 0x120 ? 1 : -1];
typedef char cObjGround_chk_rotSpeed[COBJGROUND_OFS(rotSpeed) == 0x178 ? 1 : -1];
typedef char cObjGround_chk_effNo[COBJGROUND_OFS(effNo) == 0x23C ? 1 : -1];
typedef char cObjGround_chk_mot[COBJGROUND_OFS(mot) == 0x2B0 ? 1 : -1];
typedef char cObjGround_chk_ofs[COBJGROUND_OFS(ofs) == 0x2C0 ? 1 : -1];
typedef char cObjGround_chk_ground[COBJGROUND_OFS(ground) == 0x2DC ? 1 : -1];
typedef char cObjGround_chk_disabled[COBJGROUND_OFS(disabled) == 0x2E4 ? 1 : -1];
typedef char cObjGround_chk_f2E8[COBJGROUND_OFS(f2E8) == 0x2E8 ? 1 : -1];

/* func_002E64B0's messages. */
extern char D_0044E438[];
extern char D_0044E460[];
extern char D_0044E498[];
extern char D_0044E4B8[];
extern char D_0044E4E0[];
extern char D_0044E518[];

/* Create and set up the motion node's model; 0 on failure (002e63c0.c). */
int func_002E63C0(cObjGround *self);
/* The object has reached height y: lift it clear, start its ground effect, then end it or turn its
 * fall round, by the word at 0x2D8 (002e6b88.c). */
void func_002E6B88(cObjGround *self, float y);
/* groundMode 2: bounce off what the object moves into (002e7098.cc). */
void func_002E7098(cObjGround *self);

#endif /* GODHAND_COBJGROUND_H */
