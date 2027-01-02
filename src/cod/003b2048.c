/* sn-2.95.3-136 matched TU. */
#include "godhand/sif.h"

/* The handler of SIF command 0x80000000: pkt gives the IOP's command buffer. */
__attribute__((section(".text.func_003B2048")))
void func_003B2048(void *pkt, void *data)
{
    SifInitPkt *p = pkt;
    SifCmdData *cmd = data;

    cmd->iopbuf = p->buf;
}
