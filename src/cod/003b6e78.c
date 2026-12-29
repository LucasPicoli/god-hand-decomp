/* ee-2.9-991111 matched TU. */
/* 0x003B6E78, 692 bytes, Sony SDK libkernel: the timer 2 interrupt handler. Runs
 * the handler of each due alarm from the list head, stopping at the first that isn't due, then
 * programs the next compare; returns 0. A handler's return of 0 stops its alarm, -1 frees the
 * record, and anything else (0x3999 at least) is added to its schedule. */
#include "godhand/eetypes.h"
#include "godhand/gp.h"
#include "godhand/sync.h"
#include "godhand/timerCounter.h"
#include "godhand/eeRegs.h"

/* The 64-bit system time; counts a pending timer 2 overflow first. */
static __inline__ u_long GetSystemTime(void)
{
    u_int count;
    u_int mode;

    count = T2_COUNT;
    mode = T2_MODE;
    if (mode & T_MODE_OVFF) {
        D_003FBE90.overflow++;
        SetT2_B0001010_3B6A10(mode & ~T_MODE_EQUF);
        count = T2_COUNT;
    }
    return ((D_003FBE90.overflow << 16) | count) << ((mode & 3) << 2);
}

/* Run the due alarms, program the next compare and return 0. */
__attribute__((section(".text.cbTimerHandler")))
int cbTimerHandler(int cause, void *arg, void *pc)
{
    TimerCounter *a;
    u_long now;
    u_long actual;
    u_long due;
    u_long next;

    if (T2_MODE & T_MODE_EQUF) {
        for (a = D_003FBE90.head; a != 0; a = D_003FBE90.current) {
            due = alarmDue(a);
            now = GetSystemTime();
            if (now < due)
                break;
            D_003FBE90.current = UnlinkAlarm(a);
            /* cast, here and in the call: the counter id is built from the record's address */
            D_003FBE90.handling = ((u_int)a << 4) | a->id;
            /* worked out before the switch to the handler's $gp: in the call, 13 words differ (of
             * 173) */
            actual = now + a->elapsed - a->time;
            /* gp.h's others don't fit: SetGp(a->gp) 175 for 173, GH_PUTGP(a->gp) 174 for 173 */
            GH_SETGP_MEM(a->gp);
            /* cast: the id, as above */
            next = a->handler(((u_int)a << 4) | a->id, a->schedule, actual,
                              a->common, pc);
            if (next == 0) {
                a->flags &= ~TC_HANDLER;
            /* cast: -1 as the handler's unsigned 64-bit result */
            } else if (next == (u_long)-1) {
                a->id = 0;
                a->flags = 0;
                a->next = D_003FBE90.free;
                D_003FBE90.free = a;
                D_003FBE90.used--;
            } else {
                if (next < 0x3999)
                    next = 0x3999;
                a->schedule += next;
                InsertAlarm(a);
            }
        }
    }
    D_003FBE90.handling = -1;
    D_003FBE90.current = 0;
    SetNextComp(GetSystemTime());
    /* for its side effect alone: counts an overflow that came while SetNextComp ran (0x3B70AC to
     * 0x3B70EC) */
    GetSystemTime();
    GH_SYNC();
    GH_EI();
    return 0;
}
