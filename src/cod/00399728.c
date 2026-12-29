/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/libcdvd.h"

/* ee-2.9-991111 — SCE libcdvd 3.0.2, cdvd005.o :: sceCdRead */

extern volatile int D_003F8674;          /* _sceCd_c_cb_sem */
extern char  D_003F9810[];        /* _sceCd_cd_ncmd */
extern volatile int D_003F8668;          /* _sceCd_ncmd_semid */

extern int  sceCdNcmdDiskReady(void);
extern int  _sceCd_ncmd_prechk(int cmd);
extern void func_003B2850(void *p, int size);   /* sceSifWriteBackDCache */
extern void func_003B1F28();                /* scePrintf */

extern int  SignalSema(int sema);

__attribute__((section(".text.sceCdRead")))
int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode)
{
    CdReadCmd *p = &D_003F8740;
    int size;

    if (!(D_003F8678 & 1)) {
        if (sceCdNcmdDiskReady() == 6)
            return 0;
    }
    if (!_sceCd_ncmd_prechk(4))
        return 0;

    p->lbn = lbn;
    p->sectors = sectors;
    p->buf = buf;
    p->mode.trycount = mode->trycount;
    p->mode.spindlctrl = mode->spindlctrl;
    p->mode.datapattern = mode->datapattern;
    p->data = &D_003F9740;
    p->pos = &D_003F9800;

    switch (mode->datapattern) {
    case 1:
        size = sectors * 2328;
        break;
    case 2:
        size = sectors * 2340;
        break;
    case 0:
    default:
        size = sectors * 2048;
        break;
    }

    D_003F9800 = 0;
    if (!(D_003F8678 & 2))
        func_003B2850(buf, size);

    func_003B2850(&D_003F9740, 144);
    func_003B2850(p, 24);
    func_003B2850(&D_003F9800, 4);
    if (D_003F8650 > 0)
        func_003B1F28(D_0045E398);

    D_003F86A0 = 1;
    D_003F8674 = 1;
    if (sceSifCallRpc(D_003F9810, 1, 1, p, 0x18, 0, 0,
                      _sceCd_cd_read_intr, &D_003F9740) < 0) {
        D_003F86A0 = 0;
        D_003F8674 = 0;
        SignalSema(D_003F8668);
        return 0;
    }
    if (D_003F8650 > 0)
        func_003B1F28(D_0045E3B0);
    return 1;
}
