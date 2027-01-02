/* sn-2.95.3-136 matched TU. */
/* func_0010B2E8 (sn-2.95.3-136, call_loop_pad: retail has two nops at 0x10B538, before the backward
 * branch to the shared return 0; 177 for 179 instructions without it). */
#include "godhand/cDamageUnit.h"
#include "godhand/pl00.h"

/* Test one attack volume. attacker is the other side of its last hit (func_001FCF20), here what
 * the volume struck; with none, or for an object not listed here, the caller goes on to the next
 * volume. With flag set any attacker returns 1; otherwise enemy number 0x2A2 or 0x2A5 returns 0
 * at once, and actor id 0x200..0x2FF, 0x31F, 0x359, 0x35A, 0x35D, 0x3B3 or 0x440 returns 1.
 * A macro: as an inline function it is 240 for 179 instructions. The two enemy numbers as one ||
 * test give 176 for 179, and o declared inside the macro 178 for 179. */
#define PL00_CHECK_HIT(self, i, flag, o)                \
    (o) = (self)->hit[i].u.unit->attacker;              \
    if ((o) != 0) {                                     \
        if (flag)                                       \
            return 1;                                   \
        if ((o)->emNo == 0x2A2)                         \
            return 0;                                   \
        if ((o)->emNo == 0x2A5)                         \
            return 0;                                   \
        if (cGameObj_idInRange((o), 0x200, 0x300) & 0xFF)\
            return 1;                                   \
        switch ((o)->actorId) {                         \
        case 0x31F:                                     \
        case 0x359:                                     \
        case 0x35A:                                     \
        case 0x35D:                                     \
        case 0x3B3:                                     \
        case 0x440:                                     \
            return 1;                                   \
        }                                               \
    }

/* 1 or 0 from the first of the five volumes that decides, else 0. */
__attribute__((section(".text.func_0010B2E8")))
int func_0010B2E8(void *obj, int flag)
{
    pl00 *self = obj;
    cGameObj *o;

    PL00_CHECK_HIT(self, 0, flag, o)
    PL00_CHECK_HIT(self, 1, flag, o)
    PL00_CHECK_HIT(self, 2, flag, o)
    PL00_CHECK_HIT(self, 3, flag, o)
    PL00_CHECK_HIT(self, 4, flag, o)
    return 0;
}
