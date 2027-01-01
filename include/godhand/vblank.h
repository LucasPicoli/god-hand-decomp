/* include/godhand/vblank.h - state shared with the vblank handler (func_0030B148). */
#ifndef GODHAND_VBLANK_H
#define GODHAND_VBLANK_H

#include "godhand/sceDma.h"

/* Vblanks counted by the handler; the wait loop at 0x30AD7C reloads it each pass and
 * compares it unsigned (sltu). */
extern volatile unsigned int D_00753D80;
/* Nonzero while the packet waits to go. The handler clears it, so it is volatile: the main loop
 * stores it before its branch (0x30AD6C) and reads it again after its wait (0x30ADF4, 0x30AE94). */
extern volatile int D_00753D84;
/* The packet the handler sends to GIF (0x1000 bytes). */
extern char D_00752D80[];

/* Sends the waiting packet once GIF is idle and at least limit vblanks have
 * passed. A macro, not an inline function: retail reads limit after the DMA
 * test, where an inline function reads it before the call. With limit 0 the
 * test always passes, and retail still reads the counter (0x30AEB8). */
#define VBLANK_SEND_PACKET(limit)                                               \
    {                                                                           \
        if (D_00753D84 != 0 && sceDmaSync(DMA_GIF_CHAN, 1, 0) == 0              \
            && D_00753D80 >= (limit)) {                                         \
            sceDmaSend(DMA_GIF_CHAN, D_00752D80);                               \
            D_00753D84 = 0;                                                     \
        }                                                                       \
    }

/* The end-of-frame display: builds that packet (0030b870.c); half != 0 draws one field. */
void func_0030B870(int half);

/* The game's main: _start calls it (0x100238) and passes $v0 on (0x100240). */
int Game_run(void);

/* Boot and frame helpers the main loop calls. */
void Obj30E0_NoOp_E538(void);
void Obj30E0_NoOp_E540(void);
void Obj30E0_NoOp_E548(void);
void Obj30E0_NoOp_E550(void);
void Obj30E0_NoOp_E558(void);
void func_0030B298(void);
void func_0030B698(void);
void func_0030B728(void);
void func_0030CAA0(void);
void func_0030AC38(void);
void func_00306D10(void);
void func_0030B090(void);
void func_0030B420(void);
void func_0030DAD8(void);
void func_0015FC10(void);
void func_002BDBD0(int *a0);

#endif /* GODHAND_VBLANK_H */
