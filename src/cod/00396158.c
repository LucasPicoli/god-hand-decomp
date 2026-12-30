/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 */

#include <godhand/sync.h>
#include "godhand/libgraph.h"

extern sceGsGParam *GetD003F8560_395388(void);
extern short sceGszbufaddr(short psm, short w, short h);
extern int sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h,
                              short dx, short dy);

extern int sceGsSetDefDrawEnv2(sceGsDrawEnv2 *draw, short psm, short w, short h,
                               short ztest, short zpsm);
extern int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y,
                            short w, short h, unsigned char r, unsigned char g,
                            unsigned char b, unsigned char a, u_int z);

__attribute__((section(".text.func_00396158")))
void func_00396158(sceGsDBuffDc *db, short psm, short w, short h,
                  short ztest, short zpsm, short clear)
{
    sceGsGParam *gp;
    short x;
    short y;
    int zbp;

    gp = GetD003F8560_395388();
    sceGsSetDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw1, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv2(&db->draw2, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&db->draw1b, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv2(&db->draw2b, psm, w, h, ztest, zpsm);
    if (clear != 0) {
        x = 2048 - (w >> 1);
        y = 2048 - (h >> 1);
        sceGsSetDefClear(&db->clear, ztest, x, y, w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(&db->clearb, ztest, x, y, w, h, 0, 0, 0, 0, 0);
    }
    *(u_long128 *)&db->giftag0 = 0;
    *(u_long128 *)&db->giftag1 = 0;
    db->giftag0.NLOOP = clear ? 0x16 : 0x10;
    db->giftag0.EOP   = 1;
    db->giftag0.NREG  = 1;
    db->giftag0.REGS0 = 0xE;
    db->giftag1.NLOOP = clear ? 0x16 : 0x10;
    db->giftag1.EOP   = 1;
    db->giftag1.NREG  = 1;
    db->giftag1.REGS0 = 0xE;
    zbp = sceGszbufaddr(psm, w, h);
    if (gp->sceGsInterMode == 1 && gp->sceGsFFMode == 1)
        goto adjust;
    if (gp->sceGsInterMode != 0)
        return;
adjust:
    {
        short fbp;
        int   fb;

        fb = zbp >> 1;
        fbp = fb;
        db->disp[1].dispfb.FBP = fbp;
        /* (sceGsFrame *): the FRAME registers' FBP field */
        ((sceGsFrame *)&db->draw1.frame1)->FBP = fb;
        ((sceGsFrame *)&db->draw2.frame2)->FBP = fb;
    }
}
