/* include/godhand/cSubScr.h - the sub screen manager and its menu screens (sn code at 0x160000..0x16Cxxx).
 *
 * D_003BD930 points at the one cSubScr. It runs a stack of sub screens (the
 * pause menu, the shop, and so on); each screen is a cIDObj embedded in
 * it, and the selN fields are those screens' selection bytes (each at 0x64 in
 * its screen). Field names are ours; offsets are exact.
 */
#ifndef GODHAND_CSUBSCR_H
#define GODHAND_CSUBSCR_H

#include "godhand/cSubScrMap.h"

#define SUBSCR_ENTS 9

/* One sub screen the manager can open. */
typedef struct SubScrEnt {
    int kind;                           /* 0x0 */
    struct cIDObj *screen;              /* 0x4 */
} SubScrEnt;                            /* 0x8 */
typedef char SubScrEnt_size_check[sizeof(SubScrEnt) == 0x8 ? 1 : -1];

typedef struct cSubScr {
    SubScrEnt ents[SUBSCR_ENTS];        /* 0x000 searched by func_0015FD18 */
    int kind;                   /* 0x48 open screen, -1 when closed */
    int nextKind;               /* 0x4C screen the running switch opens */
    short open;                 /* 0x50 step of the manager (func_001601D8) */
    short step;                 /* 0x52 step of the save, load and movie calls */
    char pad054[0x374 - 0x54];
    unsigned char sel374;       /* 0x374 screen 1 selection */
    char pad375[0x684 - 0x375];
    unsigned char sel684;       /* 0x684 screen 2 selection */
    char pad685[0x794 - 0x685];
    unsigned char sel794;       /* 0x794 screen 0/3 selection */
    char pad795[0x8E4 - 0x795];
    unsigned char sel8E4;       /* 0x8E4 screen 4 selection */
    char pad8E5[0xA24 - 0x8E5];
    unsigned char selA24;       /* 0xA24 screen 5 selection */
    char padA25[0xB44 - 0xA25];
    unsigned char selB44;       /* 0xB44 screen 6 selection */
    char padB45[0xB9C - 0xB45];
    signed char movieNo;        /* 0xB9C func_00160FF0 plays movie movieNo + 2 */
    char padB9D[0xC04 - 0xB9D];
    unsigned char selC04;       /* 0xC04 screen 8 selection */
    char padC05[0xCA4 - 0xC05];
    unsigned char selCA4;       /* 0xCA4 screen 7 selection */
    char padCA5[0xED0 - 0xCA5];
    unsigned int color;         /* 0xED0 overlay colour, low 24 bits rgb, top byte alpha */
    unsigned char fadeState;    /* 0xED4 state of the overlay fade (FadeOverlay_tick); func_001601D8
                                 * also sets it to 1 once its screen fade has started */
    char padED5[3];
    int fadeTick;               /* 0xED8 counts up while the overlay fades */
    unsigned char unkEDC;       /* 0xEDC */
    signed char mode;           /* 0xEDD panel layout of the menus: 0 = four rows, 1 = two */
    char padEDE[2];
    unsigned int saved5D8;      /* 0xEE0 GameWork flags5D8 while open */
    unsigned int saved5E0;      /* 0xEE4 GameWork flags5E0 while open */
    int stack[9];               /* 0xEE8 kinds opened, innermost last */
    unsigned char stackSel[9];  /* 0xF0C the selection each was left on */
    unsigned char depth;        /* 0xF15 */
    char padF16[2];
    union {
        int color;              /* GameWork.bgColor */
        unsigned char rgb[4];
    } savedBg;                  /* 0xF18 the background colour kept while a movie runs */
} __attribute__((aligned(8))) cSubScr;  /* func_001601D8 reads 0xED8..0xEDF with one ld */
typedef char cSubScr_kind_check[(int)&((cSubScr *)0)->kind == 0x48 ? 1 : -1];

/* The screen of kinds 0 and 3 (its selection byte is sel794). The screens are
 * not laid out in cSubScr yet, so this one is reached by its offset. */
#define SUBSCR_SCREEN03(ss)  ((cSubScrMap *)((char *)(ss) + 0x730))

extern cSubScr *D_003BD930;

/* 1 when the first sub screen opened is of kind 0. Our guess: func_002CAF28 makes the test a
 * byte before branching (0x2CAF78..0x2CAF88). */
static __inline__ unsigned char cSubScr_isBase0(cSubScr *self)
{
    if (self->stack[0] == 0)
        return 1;
    return 0;
}
/* The manager's frame: opens, switches and closes the menu screens (001601d8.c). */
void func_001601D8(cSubScr *self);
/* The save and load screens' and the movie's steps: nonzero once done (00160e78.c, 0013eba0.c,
 * 00160ff0.c). */
int func_00160E78(cSubScr *self);
int func_00160F38(cSubScr *self);
int func_00160FF0(cSubScr *self);
/* Advance the overlay fade one tick (00160c48.c). */
void FadeOverlay_tick(cSubScr *self);
extern void cSubScr_SubScrOn(cSubScr *self, int kind, unsigned char sel, unsigned char arg);
void func_0015FF10(void *self);
/* The screen listed under kind, or 0 (0015fd18.c). */
struct cIDObj *func_0015FD18(cSubScr *self, int kind);
/* The open screen, or 0 (0015fd18.c). */
struct cIDObj *Obj0000_Call_func_0015FD18_Field_48_161288(cSubScr *self);
/* func_0015FF10 on the sub screen. */
void Tramp_func_0015FF10_001612A8_1612A8(void *self);

/* A room start passes D_003BD930 (0015fee0.c). */
void func_0015FEE0(cSubScr *t);

#endif /* GODHAND_CSUBSCR_H */
