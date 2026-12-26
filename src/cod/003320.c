/* cygnus-2.96 matched TU — CRI libadxe; dtx_destroy_rmt recovered from recvx-decomp (CC0). */
#include "godhand/IopXfer.h"
#include "godhand/criStm.h"

typedef signed int Sint32;
typedef unsigned int Uint32;
extern Sint32 D_007561C0[];   /* dtx_sbuf */
extern char   D_003D8D40;     /* dtx_cd (sceSifClientData; pass &) */
extern Sint32 D_007562C0[];   /* dtx_rbuf */
extern int func_003B3128(void *cd, int rno, int mode, void *sbuf, int ssize,
                          void *rbuf, int rsize, void *efunc, void *epara);  /* sceSifCallRpc */

__attribute__((section(".text.dtx_destroy_rmt")))
void dtx_destroy_rmt(Sint32 rmt) {
    D_007561C0[0] = rmt;
    func_003B3128(&D_003D8D40, 3, 0, D_007561C0, sizeof(Uint32), D_007562C0, 0, 0, 0);
}

extern void func_00332778(void);

/* Waits for the slot's send to finish, destroys its remote object and clears the slot.
 * dtx_destroy_rmt has to be defined above: with only its declaration, the delay slot of the branch
 * at 0x332330 stays empty, 27 for 25 instructions. */
__attribute__((section(".text.DTX_Destroy")))
void DTX_Destroy(IopXfer *x)
{
    x->active = 0;
    while (x->state == 1)
        func_00332778();
    dtx_destroy_rmt(x->rmt);
    func_003A52F0(x, 0, sizeof(IopXfer));
}
