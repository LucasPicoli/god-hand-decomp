/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"
#include "godhand/cTaskManager.h"
#include "godhand/rand.h"
#include "godhand/vblank.h"
#include "godhand/eeRegs.h"
#include "godhand/sceDma.h"
#include "godhand/newlibString.h"
#include "godhand/cMovie.h"
#include "godhand/drawQueue.h"
#include "godhand/texBank.h"
#include "godhand/padWork.h"
#include "godhand/cFont.h"
#include "godhand/classFADE.h"
#include "godhand/cDvd.h"
#include "godhand/cSnd.h"
#include "godhand/lensFlare.h"
#include "godhand/globals.h"

extern int D_00752CE4;

extern void __main(void);
extern void Obj30E0_NoOp_E538(void);
extern void Obj30E0_NoOp_E540(void);
extern void Obj30E0_NoOp_E548(void);
extern void Obj30E0_NoOp_E550(void);
extern void Obj30E0_NoOp_E558(void);
extern void func_0030B298(void);
extern void func_0030B698(void);
extern void func_0030B728(void);
extern int sceGsSyncV(int mode);
extern void func_002B4BC0(cMovie *self);
extern void func_002B4A50(cMovie *self);
extern void func_0030CAA0(void);
extern void func_0030AC38(void);
extern void func_0031A538(void *set);
extern void func_0015B0C0(void);
extern void func_00306D10(void);
extern void func_0031A338(void *set);
extern void func_0030B090(void);
extern void func_0030B420(void);
extern void func_00150AA8(char *self);
extern void func_002BDBD0(void *a0);
extern void func_002BE200(void *self);
extern void func_0030DAD8(void);
extern void DebugView_printShown(cFont *self);
extern void cTaskManager_runAllMatching(cTaskManager *self);
extern void func_00307388(classFADE *self);
extern void cSnd_update(cSnd *self);
extern void func_0015FC10(void);
extern int Obj0000_Get_Byte_D_0061B670(void);

/* Sends the waiting packet once GIF is idle, as in 0030b148.c. */
/* A macro: retail reads D_00753D80 and drops it (0x30AEB8). Without that read: 274 for 276. */
#define VBLANK_SEND_PACKET(limit)                                               \
    {                                                                           \
        if (D_00753D84 != 0 && sceDmaSync(DMA_GIF_CHAN, 1, 0) == 0              \
            && D_00753D80 >= (limit)) {                                         \
            sceDmaSend(DMA_GIF_CHAN, D_00752D80);                               \
            D_00753D84 = 0;                                                     \
        }                                                                       \
    }

/* Marks the packet as waiting, then runs the movie library until count reaches the frame's
 * length: frameWait as it is during a cutscene, otherwise unk569, which is copied to frameWait. */
/* A macro: each counter is its own symbol (0x30AD7C, 0x30AE20). As a function: 274 for 276. */
/* GameFlag_test: the mask is loaded early, at 0x30ACF4. With a plain &: 126 words differ. */
/* flags5E4 not through g: its address is formed again (0x30AD58). Through g: 265 words differ. */
#define WAIT_TICKS(g, count)                                                    \
    {                                                                           \
        D_00753D84 = 1;                                                         \
        if (GameFlag_test(D_007474A0.flags5E4, SYSFLAG_EVENT_RUNNING)) {        \
            while ((count) < (g)->frameWait) {                                  \
                func_002B4BC0(&D_005E79D0);                                     \
            }                                                                   \
        } else {                                                                \
            (g)->frameWait = (g)->unk569;                                       \
            while ((count) < (g)->unk569) {                                     \
                func_002B4BC0(&D_005E79D0);                                     \
            }                                                                   \
        }                                                                       \
    }

/* Starts the game's systems, then runs one frame after another and never returns. A frame waits
 * for its time (vblanks, or timer 0 interrupts in PAL mode), sets the values for 30 FPS or, when
 * unk569 is 1, for 60, swaps the buffers, sends the last frame's packets and starts new ones, and
 * checks the reset buttons. If flags then has 0x8000 without 0x4000, everything is shut down and
 * started again. Otherwise the frame goes on: textures, vibration, pads, the PAL screen pass
 * unless flags5D8 has 0x8000, debug text, a new random value, tasks, the fade, disc, sound, the
 * movie library once more unless at 60 FPS, the screen filters, and the lens flare when
 * D_0061B670 is set. The helper is our guess. */
static __inline__ int runGame(void)
{
    /* Held in $s0 from 0x30ACDC. With D_007474A0 in its place: 282 for 276 instructions. */
    GameWork *g = &D_007474A0;

    func_0030B728();
    g->field = sceGsSyncV(0);
    for (;;) {
        func_003A52F0(&D_00747A2C, 0, 0x14);
        D_00752CE4 -= T1_COUNT;
        D_00753D84 = 0;
        while (sceGsSyncPath(1, 0) != 0) {
        }
        if (!GameWork_isPal()) {
            WAIT_TICKS(g, D_00753D80)
            if (D_00753D84 != 0) {
                sceGsSyncV(0);
            }
        } else {
            WAIT_TICKS(g, D_00753D88)
            VBLANK_SEND_PACKET(0)
        }
        g->frameStep = 1.0f;
        g->unk560 = 4;
        g->frameRate = 30;
        g->frameShift = 0;
        if (g->unk569 == 1) {
            /* Retail's order (0x30AF10 to 0x30AF1C). With frameRate third: 4 words differ. */
            g->frameRate = 60;
            g->frameStep = 0.5f;
            g->unk560 = 2;
            g->frameShift = 1;
        }
        func_002B4A50(&D_005E79D0);
        D_00753D80 = 0;
        D_00753D88 = 0;
        func_0030CAA0();
        func_0030AC38();
        func_0031A538(D_00754C80);
        g->frame++;
        func_0015B0C0();
        func_00306D10();
        func_0031A338(D_00754C80);
        func_0030B090();
        /* flags by its own symbol (0x30AF80). As g->flags: 68 words differ. */
        /* Two ifs: retail tests bit by bit (0x30AF88, 0x30AF90). With &&: 274 for 276. */
        if (D_00747A24 & 0x8000) {
            if (!(D_00747A24 & 0x4000)) {
                func_0030B420();
                /* Compiles to a jump back to 0x30ACD8 (0x30AFA4). As an outer loop: 278 for 276. */
                return runGame();
            }
        }
        func_00150AA8(D_004664A0);
        func_002BDBD0(D_005E80E0);
        func_002BE200(D_005E8140);
        /* GameFlag_test: retail shifts the byte (0x30AFE4, 0x30AFE8). With &: 2 words differ. */
        if (GameWork_isPal() && !GameFlag_test(D_007474A0.flags5D8, 0x8000)) {
            func_0030DAD8();
        }
        DebugView_printShown(D_003C2380.font);
        irand();
        /* Not through g: retail forms the address again (0x30B01C). Through g: 274 for 276. */
        D_007474A0.frameRand = fRand1_1();
        cTaskManager_runAllMatching(&D_00752C00);
        func_00307388(&D_00747470);
        cDvd_step(&D_00583F20);
        cSnd_update(&D_005FEE00);
        if (g->unk569 >= 2) {
            func_002B4BC0(&D_005E79D0);
        }
        func_0015FC10();
        if (Obj0000_Get_Byte_D_0061B670() != 0) {
            func_002F1758();
        }
    }
}

/* The game's main: _start calls it (0x100238) and passes its result to exit (0x100240). Runs the
 * constructors, five empty functions and the boot setup, clears the GS vblank event, starts
 * timer 1 and runs the game. */
__attribute__((section(".text.func_0030AC40")))
int func_0030AC40(void)
{
    __main();
    Obj30E0_NoOp_E538();
    Obj30E0_NoOp_E540();
    Obj30E0_NoOp_E548();
    Obj30E0_NoOp_E550();
    Obj30E0_NoOp_E558();
    func_0030B298();
    GS_CSR |= 8;
    T1_MODE = 0x8B;
    func_0030B698();
    return runGame();
}
