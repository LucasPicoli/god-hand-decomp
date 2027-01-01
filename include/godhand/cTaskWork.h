/* include/godhand/cTaskWork.h - cTaskWork, one task thread owned by cTaskManager.
 *
 * A cTaskWork wraps an EE kernel thread. tid is -1 while no thread exists.
 * owner points at the manager record; word 10 of it is the semaphore that
 * cTaskWork_exit signals. Offsets are exact; every body that uses this
 * header builds byte-identical to retail.
 */
#ifndef GODHAND_CTASKWORK_H
#define GODHAND_CTASKWORK_H

#define TASKWORK_NO_THREAD  (-1)
#define TASKWORK_SEMA_WORD  10      /* index of the semaphore in *owner */
#define TASKFN_ARG1         1       /* kind: call fn with arg */

typedef struct cTaskWork {
    int *owner;                 /* 0x00 manager record */
    int tid;                    /* 0x04 kernel thread id, -1 when none */
    int unk08;
    unsigned short running;     /* 0x0C nonzero while the task is alive */
    unsigned short sleep;       /* 0x0E frames to sleep, set by cTaskWork_sleep */
    char unk10[4];
    /* 0x14 the task's body. No parameter list: by kind it is called with arg
     * or with no argument. */
    void (*fn)();
    int arg;                    /* 0x18 passed to fn when kind is TASKFN_ARG1 */
    char unk1C[2];
    unsigned short kind;        /* 0x1E TASKFN_ARG1, anything else: fn takes no argument */
    char unk20[0x30];
    unsigned char attr;         /* 0x50 copied into each task this one starts */
    char unk51[7];
} cTaskWork;                    /* 0x58, TASKMGR_WORK_SIZE */

typedef char cTaskWork_chk_sleep[(int)&((cTaskWork *)0)->sleep == 0x0E ? 1 : -1];
typedef char cTaskWork_chk_fn[(int)&((cTaskWork *)0)->fn == 0x14 ? 1 : -1];
typedef char cTaskWork_chk_arg[(int)&((cTaskWork *)0)->arg == 0x18 ? 1 : -1];
typedef char cTaskWork_chk_kind[(int)&((cTaskWork *)0)->kind == 0x1E ? 1 : -1];
typedef char cTaskWork_chk_attr[(int)&((cTaskWork *)0)->attr == 0x50 ? 1 : -1];

/* Stop the task: clear running, then end its thread. */
void cTaskWork_kill(cTaskWork *self);
/* Called by the task itself: sleep for frames frames, waking the manager first
 * (retail sleep__9cTaskWorkUs). */
void cTaskWork_sleep(cTaskWork *self, unsigned short frames);
/* Called by the task itself: mark it stopped; when it has a thread, also
 * wake the manager and leave the thread. With tid -1 it only clears running. */
void cTaskWork_exit(cTaskWork *self);
/* Set self's body to fn, called with no argument, and mark it ready (running = 2);
 * the manager's next cTaskWork_step creates its thread. */
void func_002D5890(cTaskWork *self, void (*fn)(void));
/* Task body: call fn (with arg when kind is TASKFN_ARG1), then end the task. */
void TaskFnWork_runAndExit(cTaskWork *self);

#endif
