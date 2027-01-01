/* include/godhand/cDvd.h - the disc read queue.
 *
 * cDvd owns 32 read jobs of 0x88 bytes each, one running job pointer in front
 * of them, and a counter that hands out job ids. A caller gets an id back from
 * ReadAlloc and later asks Check or CheckWait whether that id is still
 * pending. State 1 on a job means it is queued.
 *
 * Method names come from the retail symbol table. Field names are ours, taken
 * from the methods that read and write them. Offsets are exact. A field we
 * can't name yet stays as unkNN padding.
 */
#ifndef GODHAND_CDVD_H
#define GODHAND_CDVD_H

#define CDVD_JOB_NUM   32

struct cHeap;

typedef struct cDvdJob {
    int state;                          /* 0x00 0 = free, 1 = queued */
    int id;                             /* 0x04 handed back to the caller */
    int fileNo;                         /* 0x08 index of the file on the disc */
    char unk0C[0x60];                   /* 0x0C file lookup key */
    unsigned int arg6C;                 /* 0x6C sort key of func_00201290 (sltu, 0x20146C) */
    int arg70;                          /* 0x70 */
    int blockNum;                       /* 0x74 size in 0x800-byte blocks */
    int size;                           /* 0x78 size in bytes */
    int align;                          /* 0x7C buffer alignment argument */
    void *buf;                          /* 0x80 where the data lands */
    void *adxf;                         /* 0x84 ADXF handle of the file, 0 if none */
} cDvdJob;                              /* 0x88 */

typedef struct cDvd {
    cDvdJob *cur;                       /* 0x000 job being read, 0 = idle */
    cDvdJob job[CDVD_JOB_NUM];          /* 0x004 */
    int idCounter;                      /* 0x1104 last id handed out */
    int queueNum;                       /* 0x1108 */
    unsigned char state;                /* 0x110C 0 idle, 1 counting down (cDvd_stepState) */
    char unk110D[3];
    int timer;                          /* 0x1110 frames before state drops back to 0 */
} cDvd;                                 /* 0x1114 */

/* The label D_00583F20 spans 0x1118 bytes (the next one, D_00585038, is at
 * 0x585038); the 4 bytes after the record are not read by name yet. */

typedef char cDvd_chk_state[(int)&((cDvd *)0)->state == 0x110C ? 1 : -1];
typedef char cDvd_chk_timer[(int)&((cDvd *)0)->timer == 0x1110 ? 1 : -1];

extern cDvdJob *func_002017A8(cDvd *self);               /* take a free job */
extern int func_00201788(cDvd *self);                    /* next job id */
extern void func_00201228(cDvd *self, cDvdJob *job);     /* give a job back */
extern void func_00201290(cDvd *self);                   /* sort the jobs, start the first */
void cDvd_startJobHeap(cDvd *self, cDvdJob *job);
/* Empty the queue and clear the record. */
void cDvd_init(cDvd *self);
/* Drop the running job and give every queued job back. */
void cDvd_cancelAll(cDvd *self);
extern void func_00324008(void *adxf);                   /* run when a running job is dropped */
extern void FreeObjectSlot_2018F0(cDvd *self);
extern cDvd D_00583F20;                                 /* the game's read queue */

/* Queue a read of file name into a buffer taken from heap and store the
 * buffer in *outBuf (retail ReadAlloc__4cDvdPCcPPvR5cHeap6eDvdIdUiUiUi).
 * Returns the job id (id when nonzero, else a new one), 0 on failure; size,
 * when nonzero, replaces the file's size in bytes. */
int cDvd_ReadAlloc(cDvd *self, const char *name, void **outBuf, struct cHeap *heap, int id,
                   unsigned int size, unsigned int arg70, unsigned int arg6C);
/* Queue a read of file name into buf, rounded up to 64 bytes. id 0 takes the
 * next job id; size, when nonzero, replaces the file's size in bytes. Returns
 * the job id, 0 on failure. */
int cDvd_ReadToBuffer(cDvd *self, char *name, unsigned int buf, int id, int size, int arg70,
                      int arg6C);
/* 2 if job id is running, 1 if it is queued, 0 if unknown (or id is 0). */
int cDvd_Check(cDvd *self, int id);
/* Sleep a frame at a time while job id is pending, then one frame more. */
void cDvd_CheckWaitFrame(cDvd *self, int id);
/* Step the queue until job id is no longer pending (retail CheckWait__4cDvd6eDvdId). */
void cDvd_CheckWait(cDvd *self, int id);
/* Cancel job id, running or queued; 1 if one was found. With no running job
 * it returns 0 at once, without searching the queue (beqz at 0x200F7C). */
int cDvd_cancel(cDvd *self, int id);
/* 1 if the disc's file table has name (retail FileExist__4cDvdPCc). */
int cDvd_FileExist(cDvd *self, const char *name);
/* self's state byte. */
int GetField_110C_2019F8(cDvd *self);
/* Step the disc state: a hit sets state 1 with a 90-frame timer; state 1 counts the timer down
 * once the disc is ready and the queue idle, then drops to 0. Returns the state. */
unsigned char cDvd_stepState(cDvd *self);
/* One step of the queue by queueNum: 1 starts the next job, 2 polls the
 * running one, anything else idles. */
void cDvd_step(cDvd *self);

#endif
