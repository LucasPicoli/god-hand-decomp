/* include/godhand/timerCounter.h - the EE kernel's timer counter records and the timer 2 alarms
 * that run their handlers (ee-2.9 code from 0x3B6A30). Field names are ours. A counter id is the
 * record's address shifted left 4, or'd with the record's id field.
 */
#ifndef GODHAND_TIMERCOUNTER_H
#define GODHAND_TIMERCOUNTER_H

#define TC_ERR_BAD_ID       0x80008002
#define TC_ERR_BUSY         0x80000010
#define TC_ERR_NO_COUNTER   0x80008005  /* the free list is empty */
#define TC_ID_MASK          0x3FF
#define TC_RUN              1       /* flags bit: counter is running */
#define TC_HANDLER          2       /* flags bit: a handler is set */

/* volatile: these five are the state the library shares between interrupt handlers and its other
 * callers: timer 2's writes id, overflow, used and handling, and the SIF ones write id, serial and
 * used through iSetTimerAlarm (0x3B2DC8, 0x3B2F28). No access needs it to be correct: each runs in
 * a handler, between DIntr and EIntr, or in InitTimer before the interrupt is enabled. It is here
 * because retail's accesses are those of volatile members, which the compiler may not drop, merge
 * or move into a delay slot:
 *   id        read back right after its store (0x3B7260, 0x3B7264)
 *   serial    the same (0x3B724C, 0x3B7250)
 *   overflow  loaded for a result nobody uses (0x3B70EC)
 *   used      kept out of the delay slots at 0x3B7210 and 0x3B6FFC
 *   handling  its address isn't folded into the load (0x3B7308, 0x3B730C)
 * flags is plain: iStartTimerCounter tests the value it stores without loading it again (0x3B7344
 * to 0x3B7350). */
typedef struct TimerCounter {
    struct TimerCounter *next;  /* 0x00 free list, or alarm list */
    struct TimerCounter *prev;  /* 0x04 alarm list */
    volatile int id;            /* 0x08 low 10 bits of the counter id */
    unsigned int flags;         /* 0x0C TC_RUN | TC_HANDLER */
    unsigned long time;         /* 0x10 system time at start */
    unsigned long elapsed;      /* 0x18 count carried over */
    unsigned long schedule;     /* 0x20 count the handler is due at */
    /* 0x28: 0 stops the alarm, -1 frees the record, else counts to the next run */
    unsigned long (*handler)(int id, unsigned long schedule, unsigned long actual, void *common,
                             void *pc);
    void *gp;                   /* 0x2C handler $gp */
    void *common;               /* 0x30 handler common argument */
    char unk34[0x40 - 0x34];
} TimerCounter;
typedef char TimerCounter_size_check[sizeof(TimerCounter) == 0x40 ? 1 : -1];
typedef char TimerCounter_handler_check[(int)&((TimerCounter *)0)->handler == 0x28 ? 1 : -1];
typedef char TimerCounter_common_check[(int)&((TimerCounter *)0)->common == 0x30 ? 1 : -1];

typedef struct TimerCtl {
    volatile unsigned long overflow; /* 0x00 timer 2 overflows */
    int intcHandler;            /* 0x08 AddIntcHandler2's result */
    volatile int serial;        /* 0x0C last serial handed out */
    volatile int used;          /* 0x10 counters allocated */
    TimerCounter *free;         /* 0x14 free list */
    TimerCounter *head;         /* 0x18 alarm list */
    volatile int handling;      /* 0x1C id of the alarm being handled, -1 = none */
    TimerCounter *current;      /* 0x20 the alarm after it */
} TimerCtl;
typedef char TimerCtl_free_check[(int)&((TimerCtl *)0)->free == 0x14 ? 1 : -1];
typedef char TimerCtl_current_check[(int)&((TimerCtl *)0)->current == 0x20 ? 1 : -1];

extern TimerCtl D_003FBE90;

/* An alarm set with SetTimerAlarm: AlarmHandler's argument, and what it calls. */
typedef struct Alarm {
    struct Alarm *next;         /* 0x00 free list */
    int id;                     /* 0x04 the timer counter that runs it */
    /* 0x08: called as a TimerCounter's handler is, with the alarm's id; 0 frees the alarm */
    unsigned long (*fn)(int id, unsigned long schedule, unsigned long actual, void *arg);
    void *arg;                  /* 0x0C */
} Alarm;

extern Alarm D_00783C40[64];
extern Alarm *volatile D_00784040;  /* the free list */

/* Take an alarm off the free list; 0 when it is empty. */
static __inline__ Alarm *AllocAlarm(void)
{
    Alarm *p;

    p = D_00784040;
    if (p != 0) {
        D_00784040 = p->next;
    }
    return p;
}

/* Put p back on the free list and clear its id.
 * (volatile Alarm *): with a plain pointer, 74 for 75 instructions in SetTimerAlarm and 59 for
 * 60 in iSetTimerAlarm. */
static __inline__ void FreeAlarm(volatile Alarm *p)
{
    Alarm *old;

    old = D_00784040;
    D_00784040 = (Alarm *)p;
    p->next = old;
    p->id = 0;
}

/* The handler of an alarm's timer counter: run a->fn, and free a when it returns 0. */
unsigned long AlarmHandler(int id, unsigned long schedule, unsigned long actual, Alarm *a);

/* When a's handler is due, as a system time. */
static __inline__ unsigned long alarmDue(TimerCounter *a)
{
    return a->schedule + a->time - a->elapsed;
}

extern unsigned long iGetTimerSystemTime(void);
/* Take a counter off the free list and return its id, or TC_ERR_NO_COUNTER. */
int iAllocTimerCounter(void);
/* The same with interrupts disabled. */
int AllocTimerCounter(void);
/* Start counter id, and its alarm if it has a handler; 0, 1 if it ran already, or a TC_ERR_*. */
int iStartTimerCounter(int id);
/* Put a into the alarm list, ordered by when it is due. */
void InsertAlarm(TimerCounter *a);
/* Take t out of the alarm list; returns the alarm after it. */
extern TimerCounter *UnlinkAlarm(TimerCounter *t);
/* Program timer 2's compare for the earliest alarm; now is the system time. */
void SetNextComp(unsigned long now);
/* Timer 2's interrupt handler: run the due alarms and program the next compare; returns 0. */
int cbTimerHandler(int cause, void *arg, void *pc);
extern void SetT2(unsigned int reg, int value);
/* Write timer 2's count, mode and compare registers through SetT2. */
void SetT2_B0001000_3B6A00(int count);
void SetT2_B0001010_3B6A10(int mode);
void SetT2_B0001020_3B6A20(int comp);

#endif
