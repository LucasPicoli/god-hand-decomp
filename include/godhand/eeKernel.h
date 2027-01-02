/* include/godhand/eeKernel.h - EE kernel calls: interrupt enable and disable (0x3B63A0, 0x3B63F0),
 * DMA controller handlers and the thread calls. */
#ifndef GODHAND_EEKERNEL_H
#define GODHAND_EEKERNEL_H

/* DIntr: disable interrupts; nonzero when they were enabled. */
int DIntr(void);
/* Enable interrupts. */
int EIntr(void);

/* DMA controller interrupt handlers and channel interrupt masks. */
int AddDmacHandler(int chan, int (*handler)(int), int next);
int AddDmacHandler2(int chan, int (*handler)(int, void *), int next, void *arg);
int RemoveDmacHandler(int chan, int hid);
int func_003B0810(int cause);   /* EnableDmac */
int func_003B07A8(int cause);   /* DisableDmac */

/* A thread's parameters, as ReferThreadStatus fills them in. */
struct ThreadParam {
    int status;                 /* 0x00 */
    void *entry;                /* 0x04 */
    void *stack;                /* 0x08 */
    int stackSize;              /* 0x0C */
    void *gpReg;                /* 0x10 */
    int initPriority;           /* 0x14 */
    int currentPriority;        /* 0x18 */
    unsigned int attr;          /* 0x1C */
    unsigned int option;        /* 0x20 */
    int waitType;               /* 0x24 */
    int waitId;                 /* 0x28 */
    int wakeupCount;            /* 0x2C */
};                              /* 0x30 */

/* A semaphore's parameters, as CreateSema takes them. */
struct SemaParam {
    int currentCount;           /* 0x00 */
    int maxCount;               /* 0x04 */
    int initCount;              /* 0x08 */
    int numWaitThreads;         /* 0x0C */
    unsigned int attr;          /* 0x10 */
    unsigned int option;        /* 0x14 */
};                              /* 0x18 */

int CreateThread(struct ThreadParam *param);
/* Clears the saved context of dormant thread tid, then starts it with arg; -1 or StartThread's
 * result (0x3B0D00). */
int StartThread_3B0BA8(int tid, void *arg);
extern char D_00468CF0[];       /* _gp, the value a thread's $gp starts with */
int GetThreadId(void);
int ReferThreadStatus(int tid, struct ThreadParam *info);
/* Returns the thread's previous priority. */
int ChangeThreadPriority(int tid, int prio);

/* The new semaphore's id, negative on failure. */
int CreateSema(struct SemaParam *param);
int DeleteSema(int sema);
int WaitSema(int sema);
int SignalSema(int sema);
/* The requests iWakeupThread_3B0A40 leaves for topThread (0x3B0878), a ring of 512. */
typedef struct ThreadReqEnt {
    unsigned char cmd;          /* 0 wake up, 1 rotate the ready queue, 2 suspend */
    unsigned char arg;          /* a thread, or for 1 a priority */
} ThreadReqEnt;
typedef struct ThreadReqRing {
    int rd;                     /* 0x0 the entry topThread takes next */
    int wr;                     /* 0x4 the entry to fill next */
    ThreadReqEnt ent[512];      /* 0x8 */
} ThreadReqRing;
extern ThreadReqRing D_0077DF98;

/* Signal a semaphore from an interrupt handler. */
int iSignalSema(int sema);

#endif
