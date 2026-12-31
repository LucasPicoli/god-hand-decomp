/* sn-2.95.3-136: event movie play step: pause bgm and lock game flags, start the movie, wait for it to end, then restore and fade in (0x160FF0). */
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/classFADE.h"
#include "godhand/cMovie.h"
#include "godhand/globals.h"
#include "godhand/padWork.h"
#include "godhand/cSubScr.h"

/* Two lock-flag words of the game work: 0x5D8 (D_00747A78, the system flags) and 0x5E0
 * (D_00747A80). They are written through the address because retail addresses both from
 * the word at 0x5E0; as GameWork fields or as their own symbols the code changes. */
#define GW_SYSFLAGS   (*(int *)((char *)&D_007474A0 + 0x5D8))
#define GW_LOCKFLAGS  (*(int *)((char *)&D_007474A0 + 0x5E0))

__attribute__((section(".text.func_00160FF0")))
int func_00160FF0(cSubScr *self)
{
    int id;
    int *hp;

    switch (self->step) {
    case 0:
        id = self->movieNo + 2;
        hp = &D_00566E40;
        KeyStop();
        cSnd_BattleBgmAllPause(&D_005FEE00, 1.0f);
        GW_LOCKFLAGS |= 0x4000000;
        GW_LOCKFLAGS |= 0x2000000;
        GW_LOCKFLAGS |= FLAGS5E0_ENEMY_CLIP;
        GW_LOCKFLAGS |= 0x80000000;
        GW_LOCKFLAGS |= 0x200000;
        GW_LOCKFLAGS |= 0x20000000;
        GW_LOCKFLAGS |= 0x10000000;
        GW_LOCKFLAGS |= 0x8000000;
        GW_SYSFLAGS |= 0x80000000;
        GW_SYSFLAGS |= 0x40000000;
        GW_SYSFLAGS |= 0x20000000;
        GW_SYSFLAGS |= 0x10000000;
        GW_SYSFLAGS |= 0x80000;
        GW_SYSFLAGS |= 0x40000;
        *hp = cMovie_Start(&D_005E79D0, id, 0);
        D_00566E44 = 5;
        GW_LOCKFLAGS |= 0x2000000;
        /* through its address: with a plain ++ the stores before it come out in another order,
         * 8 words differ (of 166) */
        (*&self->step)++;
    case 1:
        if (--D_00566E44 > 0)
            return 0;
        cMovie_haltActive(&D_005E79D0, D_00566E40);
        self->step++;
    case 2:
        if (cMovie_GetStatus(&D_005E79D0, D_00566E40))
            return 0;
        cMovie_Stop(&D_005E79D0, D_00566E40);
        cSnd_BgmFlaggedNodeKick(&D_005FEE00, 20.0f);
        GW_LOCKFLAGS &= ~0x4000000;
        GW_LOCKFLAGS &= ~0x2000000;
        GW_LOCKFLAGS &= ~FLAGS5E0_ENEMY_CLIP;
        GW_LOCKFLAGS &= ~0x80000000;
        GW_LOCKFLAGS &= ~0x200000;
        GW_LOCKFLAGS &= ~0x20000000;
        GW_LOCKFLAGS &= ~0x10000000;
        GW_LOCKFLAGS &= ~0x8000000;
        GW_SYSFLAGS &= ~0x80000000;
        GW_SYSFLAGS &= ~0x40000000;
        GW_SYSFLAGS &= ~0x20000000;
        GW_SYSFLAGS &= ~0x10000000;
        GW_SYSFLAGS &= ~0x80000;
        GW_SYSFLAGS &= ~0x40000;
        GW_SYSFLAGS &= ~0x2000000;
        classFADE_start(&D_00747470, 0, 10, 0, 0xFF000000, 0xFF000000, 0);
        self->step = 0;
    }
    return 1;
}
