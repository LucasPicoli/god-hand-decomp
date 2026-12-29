/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

extern void SFTIM_UpdateItime(SftimWork *tim, int t);
extern int SFTIM_GetNextItime(void *tim, int t);
extern int func_0035BA50(void *hn);
extern int SFTIM_GetTime(void *hn, void *time, void *unit);
extern void sfmpv_GetDtime(SftimHn *hn, int picType, int *num, int *den);
extern int UTY_CmpTime(int timeA, int unitA, int timeB, int unitB);

/* Whether a picture of type picType (1 I, 2 P, 3 B: MpvPicAtr.h:18) comes too late to decode;
 * counts it in work->f84 when it does. It is late when SFTIM_GetTime's clock is past its time less
 * unit * num / den (sfmpv_GetDtime). An I or P picture goes by the next I picture's time instead
 * (SFTIM_GetNextItime), and an I picture updates that estimate first. Never late while
 * func_0035BA50 gives 1000 or less and f84 has reached condition 0x26, or before the clock starts
 * (now < 0). The user's skip test, when set, answers instead and nothing is counted.
 * The two record pointers and the if/else that sets time are what matches: with tim->rec[] written
 * out it's 92 for 94 instructions, with ?: 96 for 94. */
__attribute__((section(".text.sfmpv_IsLate")))
int sfmpv_IsLate(SftimHn *hn, int picType)
{
    SfdWork *work = hn->mpv.work;
    SftimWork *tim = &hn->tim;
    SftimRec *last = &tim->rec[3];
    SftimRec *base = &tim->rec[5];
    int time;
    int unit;
    int now;
    int nowUnit;
    int num;
    int den;

    if (base->valid == 0)
        time = 0;
    else
        time = last->time - base->time + tim->f164;
    unit = last->unit;
    if (tim->usrIsSkipFn != 0)
        return tim->usrIsSkipFn(hn, picType, time, unit);
    if (picType == 1)
        SFTIM_UpdateItime(tim, time);
    if (picType == 1 || picType == 2)
        time = SFTIM_GetNextItime(tim, time);
    if (func_0035BA50(hn) <= 1000 && work->f84 >= hn->cond[0x26])
        return 0;
    SFTIM_GetTime(hn, &now, &nowUnit);
    if (now < 0)
        return 0;
    sfmpv_GetDtime(hn, picType, &num, &den);
    time -= unit * num / den;
    if (UTY_CmpTime(now, nowUnit, time, unit) != 0)
        return 0;
    work->f84++;
    return 1;
}
