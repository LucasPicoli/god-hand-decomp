/* include/godhand/cOmSub.h - cOmSub, the move record a map object follows.
 *
 * An object owns one record. initMove1_pos and initMove1_ang bind it to an
 * object (obj) and one of that object's entries (ent) and copy two vectors
 * in. setReverse picks the direction the path is walked and swaps which of
 * the two end values (0x138, 0x13C) is the current pair (0x130, 0x134), then
 * recomputes the model parts: obj first, then the up to eight parts held at
 * 0xC.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_COMSUB_H
#define GODHAND_COMSUB_H

#include "godhand/cVecType.h"

#define COMSUB_PART_COUNT   8
#define COMSUB_F_HOLD_ROT   0x1         /* flags: the entry and the parts don't turn (0x1C7564) */
#define COMSUB_F_HOLD       0x2         /* flags: pos and the parts are not moved (0x1C6174) */
#define COMSUB_F_VIBRATE    0x8         /* flags: the record shakes its object */
#define COMSUB_F_LAND       0x10        /* flags: a type 2 move bounces at endPos.y (0x1C612C) */
#define COMSUB_REVERSED     1           /* setReverse argument and state */

struct cObj;
struct cGameObj;

typedef struct cOmSub {
    unsigned char mode;                 /* 0x00 cleared by setReverse */
    unsigned char reverse;              /* 0x01 1 while the path runs backwards */
    unsigned char type;                 /* 0x02 index into the move table */
    unsigned char flags;                /* 0x03 COMSUB_F_* */
    struct cObj *obj;                   /* 0x04 the object the record is bound to */
    struct cGameObj *ent;               /* 0x08 the entry of obj it follows */
    struct cGameObj *part[COMSUB_PART_COUNT]; /* 0x0C model parts to recompute, 0 ends a slot */
    float time;                         /* 0x2C time into the move */
    float length;                       /* 0x30 length of the move */
    char unk34[0x40 - 0x34];
    cVec *pos;                          /* 0x40 the position it moves: a child's anchor
                                         * (0x1C68F0), or obj's own pos (0x1C68F4) */
    char unk44[0x50 - 0x44];
    cVec vel;                           /* 0x50 type 2: velocity, initMove3_y's dir at the start
                                         * (SubRec_initCenter; 0x1C60E0) */
    char unk60[0x70 - 0x60];
    cVec basePos;                       /* 0x70 *pos at the start (initMove1_pos, 0x1C6910) */
    cVec baseRot;                       /* 0x80 ent's rot at the start (initMove1_pos, 0x1C6938) */
    cVec movePos;                       /* 0x90 travel added to basePos (0x1C7164) */
    cVec moveRot;                       /* 0xA0 travel added to baseRot (0x1C71AC) */
    cVec endPos;                        /* 0xB0 the walk's end (cOmSub_setEndPos, 0x1C77D8) */
    cVec endRot;                        /* 0xC0 (0x1C7210, 0x1C72F4) */
    cVec startPos;                      /* 0xD0 the walk's start (0x1C7184, 0x1C723C) */
    cVec startRot;                      /* 0xE0 (0x1C71CC, 0x1C7264) */
    cVec accel;                         /* 0xF0 type 2: acceleration, y is initMove3_y's highY
                                         * (0x1C6054) */
    char unk100[0x130 - 0x100];
    float curA;                         /* 0x130 current pair */
    float curB;                         /* 0x134 */
    float endA;                         /* 0x138 end pair */
    float endB;                         /* 0x13C */
    float vibFrames;                    /* 0x140 the shake's first part (0x1C6F70) */
    float vibPeriod;                    /* 0x144 its last part (0x1C6FE4) */
    float vibX;                         /* 0x148 strength in the first part (0x1C6F8C) */
    float vibY;                         /* 0x14C in the middle (0x1C7064) */
    float vibZ;                         /* 0x150 in the last part (0x1C7004) */
    float bounce;                       /* 0x154 type 2: share of vel.y kept, turned round, by
                                         * a bounce; initMove3_y's extra (0x1C662C) */
    char unk158[0x160 - 0x158];
} cOmSub;                               /* 0x160: the stride of cOmDoubleSwing's two records */

/* Runs the move one step, through the table D_00429D80 by type. Returns 0 when nothing is bound
 * (0x1C3FB0). For type 0, the one initMove1 sets, returns 1 while the move runs, and 0 on the step
 * that ends it and on every call after that (0x1C5F08, table entry 0x429DBC). */
int cOmSub_move(cOmSub *self);
/* Pick the direction the path is walked; reverse is COMSUB_REVERSED or 0. */
void cOmSub_setReverse(cOmSub *self, int reverse);
/* Put the object and the parts at the start of the walk, startPos and startRot; the init functions
 * call it (001c7310.cc). */
void func_001C7310(cOmSub *self);
/* Bind the record to child idx of obj, or to obj itself when idx is negative (0x1C68A4), and start
 * a move of frames frames by travel. easeIn and easeOut are the shares of the frames spent
 * speeding up and slowing down (0x1C40A0, 0x1C40B0). With obj 0, or no such child, the binding
 * stays as it was (0x1C689C, 0x1C68D8). The types are those of retail's name for it,
 * initMove1_pos__6cOmSubP4cObjiUiRC4cVecff (0x40B32C). */
void cOmSub_initMove1_pos(cOmSub *self, struct cObj *obj, int idx, unsigned int frames,
                          const cVec *travel, float easeIn, float easeOut);
/* The same for a turn, added to the rotation. flags is stored with bit 1 set (0x1C698C).
 * initMove1_ang__6cOmSubP4cObjiUiRC4cVecffUi in retail (0x40BDF8). */
void cOmSub_initMove1_ang(cOmSub *self, struct cObj *obj, int idx, unsigned int frames,
                          const cVec *turn, float easeIn, float easeOut, unsigned int flags);
/* The second half of initMove1_pos and initMove1_ang: start the move on the bound record
 * (0x1C6950, 0x1C6A48). */
void func_001C6968(cOmSub *self, unsigned int frames, const cVec *travel, float easeIn,
                   float easeOut);
void func_001C6A60(cOmSub *self, unsigned int frames, const cVec *turn, float easeIn,
                   float easeOut, unsigned int flags);

/* Type 2 move along dir (initMove3_y__6cOmSubP4cObjiRC4cVecfff in retail). */
void cOmSub_initMove3_y(cOmSub *self, struct cObj *obj, int idx, const cVec *dir, float highY,
                        float lowY, float extra);
/* The second half of initMove3_y: set the record up as a type 2 move and start it (001c6c30.c). */
void SubRec_initCenter(cOmSub *self, const cVec *center, float highY, float lowY, float extra);
/* What both call: set the record up as a type 0 move by a and b, forwards (001c6a90.c). */
void SubInit_init(cOmSub *self, unsigned int count, const cVec *a, const cVec *b, float w, float h,
                  unsigned int arg);
/* Start a shake of frames frames, with period more at the end (func_001C6CB8), strengths x, y and
 * z. setVibration__6cOmSubUiUifff in retail (0x40B194). */
void cOmSub_setVibration(cOmSub *self, unsigned int frames, unsigned int period, float x, float y,
                         float z);
/* This frame's shake: push and turn from movePos and moveRot (0x1C401C). */
void func_001C6CB8(cOmSub *self, cVec *push, cVec *turn);

/* Set the walk's start and end from the base and the travel, in the direction reverse
 * picks (001c7138.c). */
void func_001C7138(cOmSub *self);

typedef char cOmSub_size_check[sizeof(cOmSub) == 0x160 ? 1 : -1];
typedef char cOmSub_pos_check[(int)&((cOmSub *)0)->pos == 0x40 ? 1 : -1];
typedef char cOmSub_basePos_check[(int)&((cOmSub *)0)->basePos == 0x70 ? 1 : -1];
typedef char cOmSub_startRot_check[(int)&((cOmSub *)0)->startRot == 0xE0 ? 1 : -1];
typedef char cOmSub_vel_check[(int)&((cOmSub *)0)->vel == 0x50 ? 1 : -1];
typedef char cOmSub_accel_check[(int)&((cOmSub *)0)->accel == 0xF0 ? 1 : -1];
typedef char cOmSub_bounce_check[(int)&((cOmSub *)0)->bounce == 0x154 ? 1 : -1];
typedef char cOmSub_curA_check[(int)&((cOmSub *)0)->curA == 0x130 ? 1 : -1];

#endif
