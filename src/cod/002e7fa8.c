/* sn-2.95.3-136 matched TU. */

/* cygnus-2.96 matched TU. */
#include "godhand/espSys.h"

typedef struct {
    unsigned char pad0[0x11C];
    int flags;                            /* +0x11C */
    unsigned char pad120[0x2CB - 0x120];
    unsigned char req;                    /* +0x2CB */
} Obj_2E7FA8;

__attribute__((section(".text.func_002E7FA8")))
void func_002E7FA8(Obj_2E7FA8 *p)
{
    if (p->flags & 0x800000) return;
    if (p->req == 0) return;
    /* (LinkObj *): the local type leaves out the fields the hook reads. */
    LinkObj_callLockOn((LinkObj *)p);
}
