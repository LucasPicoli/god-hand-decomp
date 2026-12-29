/* sn-2.95.3-136 matched TU. */
/* func_00140E58: the cockpit's (DispMgr) per-frame update, skipped while bit 31 of D_00747A2C is
 * set. Unless bit 18 of D_00747A78 is set it calls NoOp_1415E0 (skipped while bit 14 of D_00747A84
 * is set), updates four sub-records and calls vtable entry 4 of every registered object whose byte
 * 0x77 is 0; while the bit is set it only updates the one at 0x1520. Then, if the boss bar, the
 * track set or the last boss bar is showing, it sets bit 1 of the gold display's mode; the banner
 * gets COCKSCROLL_FLAG_LOW for either of the first two, else COCKSCROLL_FLAG_SHIFT for the last
 * boss bar. Last, with bit 17 of D_00747A24 set, it draws a screen quad (Gp_drawGreyScreenQuad). */
#include "godhand/DispMgr.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/drawPrim.h"
#include "godhand/gameWork.h"

/* The first of the two values each display is tested on. Accessors are our guess: retail reads the
 * boss bar's through the display's own address (0x140F40) and the word after it from the cockpit's
 * (0x140F4C). */
static __inline__ void *cCockBossBar_getBoss(const cCockBossBar *self)
{
    return self->unk9C;
}

static __inline__ int TrackSet_getCount(const TrackSet *self)
{
    return self->count;
}

static __inline__ void *cCockLastBossBar_getBoss(const cCockLastBossBar *self)
{
    return self->unk9C;
}

/* Whether the boss bar, the track set and the last boss bar are showing. Retail sets 0 or 1 by
 * branches and keeps the low byte (0x140F44 to 0x140F60, 0x140F70 to 0x140F88, 0x140F98 to
 * 0x140FB4), as a function returning a byte does. */
static __inline__ unsigned char DispMgr_isBossBarOn(const DispMgr *self)
{
    if (cCockBossBar_getBoss(&self->bossBar) != 0
        && (self->bossBar.unkA0 & COCKBOSSBAR_F_READY) != 0)
        return 1;
    return 0;
}

static __inline__ unsigned char DispMgr_isTrackOn(const DispMgr *self)
{
    if (TrackSet_getCount(&self->track) != 0 && (self->track.flags & TRACKSET_READY) != 0)
        return 1;
    return 0;
}

static __inline__ unsigned char DispMgr_isLastBossBarOn(const DispMgr *self)
{
    if (cCockLastBossBar_getBoss(&self->lastBossBar) != 0
        && (self->lastBossBar.unkA0 & COCKLASTBOSSBAR_F_READY) != 0)
        return 1;
    return 0;
}

/* Move the message display if `on` is set. Retail tests the flag again here (0x140F30), after the
 * test that leads to it; the helper is our guess. */
static __inline__ void DispMgr_moveMess(DispMgr *self, unsigned char on)
{
    if (on)
        UpdateLinkedFieldsAndMove_13F1C0(&self->mess);
}

/* Set a flag of the gold display and of the banner. Two helpers are our guess; retail forms the
 * display's address first and reads the flags from it (0x140F68, 0x140FF4). */
static __inline__ void cCockPrintData_setMode(cCockPrintData *self, int bit)
{
    self->mode |= bit;
}

static __inline__ void cCockScroll_setFlag(cCockScroll *self, int bit)
{
    self->flags |= bit;
}

/* Update the cockpit's displays for one frame (see the file comment). */
__attribute__((section(".text.func_00140E58")))
void func_00140E58(DispMgr *self)
{
    unsigned long stop;     /* flags5D8 bit 18; the 64-bit type is our guess */

    if (D_00747A2C.unk00 < 0)
        return;
    stop = GameFlag_test(D_00747A2C.unk4C, 0x40000);
    if (!stop) {
        if (!(D_00747A2C.unk58 & 0x4000))
            NoOp_1415E0(self);
        func_0013C950((char *)&self->bossBar); /* cast: it takes char * */
        func_0013F5D0(&self->track);
        func_0013E970(&self->lastBossBar);
        func_001471F0((char *)&self->tutorial); /* cast: it takes char * */
        {
            int i;
            for (i = 0; i < DISPMGR_SLOT_NUM; i++) {
                /* cast: every registered object starts with DispMgrSub's head */
                DispMgrSub *e = (DispMgrSub *)self->slot[i].obj;
                if (e != 0 && e->noMove == 0)
                    /* cast: the vtable delta is in bytes */
                    e->vt[DISPMGR_SUB_MOVE].pfn((char *)e + e->vt[DISPMGR_SUB_MOVE].delta);
            }
        }
    } else {
        DispMgr_moveMess(self, stop);
    }
    if (DispMgr_isBossBarOn(self) || DispMgr_isTrackOn(self) || DispMgr_isLastBossBarOn(self))
        cCockPrintData_setMode(&self->gold, 2);
    if (DispMgr_isBossBarOn(self) || DispMgr_isTrackOn(self))
        cCockScroll_setFlag(&self->scroll, COCKSCROLL_FLAG_LOW);
    else if (DispMgr_isLastBossBarOn(self))
        cCockScroll_setFlag(&self->scroll, COCKSCROLL_FLAG_SHIFT);
    if (D_00747A24 & 0x20000)
        Gp_drawGreyScreenQuad(D_003C2FB0, 6, 5);
}
