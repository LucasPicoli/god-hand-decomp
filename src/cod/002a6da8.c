/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/cCockMess.h"
#include "godhand/cGame.h"
#include "godhand/cOmBase.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/cTaskManager.h"
#include "godhand/cTaskWork.h"
#include "godhand/criStm.h"
#include "godhand/DispMgr.h"
#include "godhand/drawPrim.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"

/* Returns at once while the UI is hidden, one of the flags5E4 bits 0x08000000, 0x20000000,
 * 0x40000000 or 0x2000000 or flags5E8 bit 0x40000000 is set, the room is 0x20, D_005CAC90's state
 * is not 4 or GameWork's byte 0x14 is set. Otherwise it shows cockpit message 0x3007, sets flags5E0
 * bits 0x02000000 and 0x20000 and, until the confirm button is down (padBtn bit 0x20 with language
 * 0, else 0x40), updates the cockpit, draws a black full-screen quad and sleeps a frame. Then it
 * restores flags5E0, clears the message number and sleeps once more. self is not read. */
__attribute__((section(".text.func_002A6DA8")))
void func_002A6DA8(cGame *self)
{
    cVec vt[4];
    PolyCtx ctx;
    int saved;

    if (TestBitOf(GAMEWORK_AT(flags), GAMEWORK_HIDE_UI_BIT))
        return;
    if (GAMEWORK_AT(flags5E4) & SYSFLAG_SUBSCR_ON)
        return;
    if (GAMEWORK_AT(flags5E4) & SYSFLAG_EVENT_RUNNING)
        return;
    if (GAMEWORK_AT(flags5E4) & SYSFLAG_SOFT_EVENT)
        return;
    if (GAMEWORK_AT(flags5E4) & 0x2000000)
        return;
    if (GAMEWORK_AT(flags5E8) & 0x40000000)
        return;
    if (D_007474A0.room == 0x20)
        return;
    if (D_005CAC90.state != 4)
        return;
    if (D_007474A0.unk14 != 0)
        return;
    saved = D_007474A0.flags5E0;
    cCockMess_SetMessNo(&Cockpit->mess, 0x3007, 0, 256.0f, 220.0f);
    D_007474A0.flags5E0 |= 0x2000000;
    D_007474A0.flags5E0 |= 0x20000;
    while (D_007474A0.language == 0 ? !(D_007474A0.padBtn & 0x20) : !(D_007474A0.padBtn & 0x40)) {
        func_00140E58(Cockpit);
        func_001410A8(Cockpit);
        /* retail stores the 0 before the clear (0x2A6ECC) */
        ctx.mode = 0;
        func_003A52F0(&ctx, 0, sizeof(ctx));
        ctx.mode |= POLYCTX_TEST;
        ctx.test = 0x30000;
        vt[0].y = vt[2].y = vt[0].x = vt[1].x = 0.0f;
        vt[2].x = vt[3].x = D_003C1184;
        vt[1].y = vt[3].y = D_003C1190;
        vt[0].z = vt[1].z = vt[2].z = vt[3].z = 65535.0f;
        vt[0].w = vt[1].w = vt[2].w = vt[3].w = 1.0f;
        Gp_draw_poly4(vt, 0x80000000, 1, &ctx, 6, 5);
        cTaskWork_sleep(D_00752C00.cur, 1);
    }
    /* stored through D_00747A80 (0x2A6FBC) */
    GAMEWORK_AT(flags5E0) = saved;
    Cockpit->mess.messNo = COCKMESS_MESS_NONE;
    cTaskWork_sleep(D_00752C00.cur, 1);
}
