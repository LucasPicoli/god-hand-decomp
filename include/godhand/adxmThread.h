/* include/godhand/adxmThread.h - ADX/Sofdec server threads (cygnus code at 0x324EB0..).
 *
 * adxm_ResumeThread and WakeupThread are not declared here: the server loop at
 * 0x324EB0 compares their results as int, while the adxm.h callers were
 * compiled against other return types, so each TU keeps its own prototype.
 */
#ifndef GODHAND_ADXMTHREAD_H
#define GODHAND_ADXMTHREAD_H

#include "godhand/eeKernel.h"

/* Per-server stop request / acknowledge flags and wake counters. */
extern volatile long D_003C8158, D_003C8160;
extern volatile long D_003C8168;        /* stored with the others by func_003257C8 (0x325800) */
extern volatile long D_003C8178, D_003C8180;
extern volatile long D_003C8188, D_003C8190;
extern volatile long D_003C8198, D_003C81A0;
extern volatile long D_003C81A8;        /* stored with the others by func_003257C8 (0x325814) */
extern volatile long D_003C8110, D_003C8118, D_003C8120;

extern volatile int D_003C80E4;         /* server busy */
extern volatile int D_003C80E8;
extern volatile int D_003C80F0;
extern volatile int D_003C80F4;
extern volatile int D_003C80FC;
extern volatile int D_003C8148;         /* the thread that ran the setup (ADXM_SetupThrd) */
extern volatile int D_003C814C, D_003C8150;    /* server thread ids */
extern volatile int D_003C81C8;
/* Retail reads and writes each of the next four through its own full address (lui, addiu, offset
 * 0), as it does the other volatiles here; plain globals of these files get a single %lo load,
 * such as D_003C80A4 at 0x325CE0. 3s-decomp (adx_mps2.c) declares all four volatile. */

/* The vsync counter: counted by the per-vsync step (0x325CC8), read by the server threads
 * (0x32CAC0). Files that use a plain %lo load of it (0x329C0C, 0x32A254, 0x32B3C4, 0x32B5F0)
 * declare it int, and 3s-decomp has the same split. */
extern volatile int D_003C7418;
/* 1 while the user vsync server runs, and that server's thread id. Retail only reads them
 * (0x325D48, 0x325D5C) and never writes them. */
extern volatile int D_003C80EC;
extern volatile int D_003C813C;
/* 1 while a vsync step runs (0x325CE4, 0x325D80), so that a step that interrupts it does nothing
 * (0x325CD0). */
extern volatile int D_003C81BC;
extern long D_003C8130;                 /* vsync steps that woke the servers */
extern int (*D_003C81C0)(int arg);      /* user callback of the vsync step */
extern char D_003C81D0[];               /* the safe server's 0x800-byte stack */
extern unsigned short D_003C81C4;       /* GS BGCOLOR debug tint */

#define GS_BGCOLOR (*(volatile unsigned long *)0x120000E0)

extern void SleepThread_3252E0(void);
extern void ExitDeleteThread(void);

extern int adxm_SuspendThread(int thid);     /* server suspend */
extern void func_00325290(int thid);
extern void ADXPS2_WakeupMainThrd(void);
extern void func_00325FD8(void);
extern int GetD003C80A8_325610(void);
extern void Forward33BC48_33BD48(void);
extern int Forward33BC48_33BD78(void);
extern int Forward33BC48_33BDA8(void);
extern void Obj0000_Increment_D_003C8100_324E98(void);

/* The safe server's thread function. */
extern void adxm_safe_proc(void);

/* Create the four server threads, each at its AdxmCfg priority. */
extern void adxm_SetupSafeThrd(void);
extern void func_00325468(void);
extern void func_003254F0(void);
extern void adxm_SetupMwIdleThrd(void);

#endif /* GODHAND_ADXMTHREAD_H */
