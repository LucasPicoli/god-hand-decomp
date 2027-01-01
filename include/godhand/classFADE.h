/* include/godhand/classFADE.h - classFADE, the screen fade.
 *
 * One fade object lives at D_00747470. start begins a fade between two
 * colours over a number of frames, status reports where it is (the state
 * byte at 0x1C), kill stops it and setOt chooses the ordering table
 * range it draws into.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CLASSFADE_H
#define GODHAND_CLASSFADE_H

#define FADE_STATE_DONE_BIT   2         /* bit of `state` that is set when the fade has run out */
#define FADE_STATE_RUN        1         /* drawn each frame; start sets it (0x307254) */
#define FADE_STATE_HOLD       2         /* the last colour stays on when time is up (0x3073FC) */
#define FADE_STATE_DONE       (1 << FADE_STATE_DONE_BIT)
#define FADE_STATE_ON_TOP     8         /* drawn with ZTST ALWAYS (0x3075C0) */
#define FADE_STATE_ON_TOP2    0x10      /* the same (0x30759C) */

/* A packed colour, and its bytes as the step reads them (0x307424..0x307540). */
typedef union FadeColor {
    unsigned int word;
    unsigned char c[4];                 /* r, g, b, a */
} FadeColor;

typedef struct classFADE {
    long alpha;                         /* 0x00 GS ALPHA_1 value, by type (0x3075E8) */
    unsigned short x;                   /* 0x08 centre, 12.4 fixed; unsigned: lhu at 0x30761C */
    unsigned short y;                   /* 0x0A (lhu at 0x30762C) */
    unsigned short w;                   /* 0x0C half the width (lhu at 0x307654) */
    unsigned short h;                   /* 0x0E half the height (lhu at 0x307664) */
    FadeColor col;                      /* 0x10 colour faded from */
    FadeColor col2;                     /* 0x14 colour faded to */
    unsigned short time;                /* 0x18 frames, shifted by the frame-rate scale */
    unsigned short count;               /* 0x1A frames run */
    unsigned char state;                /* 0x1C 0 idle, bit 2 set once the fade has finished */
    unsigned char kind;                 /* 0x1D taken from the depth 0xFFFF (0x30763C) */
    short unk1E;
    unsigned int otMin;                 /* 0x20 ordering table range, first */
    unsigned int otMax;                 /* 0x24 and last (sw 0x307784) */
#ifdef __cplusplus
    /* The methods (00307208.cc). C code calls them through the prototypes below. */
    void start(unsigned int kind, unsigned int state, unsigned int type, unsigned int col,
               unsigned int col2, unsigned int time) __asm__("classFADE_start");
    void func_00307388() __asm__("func_00307388");
    void kill() __asm__("classFADE_kill");
    int status() __asm__("classFADE_status");
    void setOt(int ot, int pri) __asm__("classFADE_setOt");
    void func_003077B0() __asm__("func_003077B0");
#endif
} classFADE;
typedef char classFADE_size_check[(sizeof(classFADE) == 0x28) ? 1 : -1];

extern classFADE D_00747470;

/* state is the initial state byte (start sets bit 0); type picks the GS
 * primitive (0, 1 or 2); time is in frames. All six arguments are unsigned,
 * as retail's start__9classFADEUiUiUiUiUiUi says. */
extern void classFADE_start(classFADE *self, unsigned int kind, unsigned int state, unsigned int type,
                            unsigned int col, unsigned int col2, unsigned int time);
extern void classFADE_kill(classFADE *self);
extern int classFADE_status(classFADE *self);
extern void classFADE_setOt(classFADE *self, int ot, int pri);
/* Step the fade (0x307388). */
void func_00307388(classFADE *self);
/* Does nothing; system start-up calls it on D_00747470 (0x30B798). */
void func_003077B0(classFADE *self);

#endif
