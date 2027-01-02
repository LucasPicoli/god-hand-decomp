/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/eeRegs.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/sif.h"

/* Set up the SIF commands once: clear the handlers and the software registers, install the two
 * system handlers and the interrupt handler of DMA channel 5, and give the IOP our command buffer.
 * When register 0x80000000 already holds the IOP's buffer (a restart) command 0x80000000 is enough;
 * otherwise wait for the IOP (bit 17 of register 4), take its buffer from register 2 and send
 * command 0x80000002. Same steps as ps2sdk's sceSifInitCmd (sifcmd.c). */
__attribute__((section(".text.sceSifInitCmd")))
void sceSifInitCmd(void)
{
    int i;

    DIntr();
    if (D_003FAE50) {
        EIntr();
        return;
    }
    D_003FAE50 = 1;
    D_0077E518.pktbuf = UNCACHED(D_0077E440);
    D_0077E518.unk04 = UNCACHED(D_0077E4C0);
    D_0077E518.iopbuf = 0;
    D_0077E518.sys_cmd_handlers = D_0077E540;
    D_0077E518.sys_cmd_handlers_max = 32;
    D_0077E518.usr_cmd_handlers = 0;
    D_0077E518.usr_cmd_handlers_max = 0;
    D_0077E518.sregs = D_0077E6C0;
    for (i = 0; i < 32; i++) {
        D_0077E540[i].func = 0;
        D_0077E540[i].data = 0;
    }
    for (i = 0; i < 32; i++)
        D_0077E6C0[i] = 0;
    D_0077E540[0].func = func_003B2048;
    D_0077E540[0].data = &D_0077E518;
    D_0077E540[1].func = func_003B2028;
    D_0077E540[1].data = &D_0077E518;
    EIntr();
    FlushCache(0);
    if (D_STAT & 0x20)      /* channel 5's interrupt flag; writing it clears it */
        D_STAT = 0x20;
    if (!(D5_CHCR & 0x100)) /* the channel isn't running */
        SifSetDChain();
    D_0077E514 = AddDmacHandler(5, _sceSifCmdIntrHdlr, 0);
    func_003B0810(5);
    /* cast: a SIF register holds an address as a plain number */
    D_0077E518.iopbuf = (void *)SifGetReg(SIF_SYSREG_SUBADDR);
    if (D_0077E518.iopbuf) {
        D_0077E500.buf = D_0077E440;
        sceSifSendCmd(SIF_CMD_CHANGE_SADDR, &D_0077E500, sizeof(D_0077E500), 0, 0, 0);
        return;
    }
    while (!(SifGetReg(SIF_REG_SMFLAG) & SIF_STAT_CMDINIT))
        ;
    D_0077E518.iopbuf = (void *)SifGetReg(SIF_REG_SUBADDR);     /* cast: as above */
    SifSetReg(SIF_SYSREG_SUBADDR, (unsigned int)D_0077E518.iopbuf); /* cast: as above */
    SifSetReg(SIF_SYSREG_MAINADDR, (unsigned int)&D_0077E518); /* cast: as above */
    D_0077E500.buf = D_0077E440;
    D_0077E500.hdr.opt = 0;
    sceSifSendCmd(SIF_CMD_INIT_CMD, &D_0077E500, sizeof(D_0077E500), 0, 0, 0);
}
