/* ee-2.9-991111 matched TU. */
#include "godhand/eeRegs.h"

extern void func_003BAD08(int a);
extern volatile u_long128 D_003FC810[];
extern u_long128 D_003FC860[];

__attribute__((section(".text.sceIpuInit")))
void sceIpuInit(void)
{
    func_003BAD08(1);
    IPU_CTRL = IPU_CTRL_RST;
    while (IPU_BUSY) {
        ;
    }
    IPU_CMD = 0;
    while (IPU_BUSY) {
        ;
    }
    IPU_in_FIFO = D_003FC810[0];
    IPU_in_FIFO = D_003FC810[1];
    IPU_in_FIFO = D_003FC810[2];
    IPU_in_FIFO = D_003FC810[3];
    IPU_in_FIFO = D_003FC810[4];
    IPU_in_FIFO = D_003FC810[4];
    IPU_in_FIFO = D_003FC810[4];
    IPU_in_FIFO = D_003FC810[4];
    IPU_CMD = 0x50000000;
    while (IPU_BUSY) {
        ;
    }
    IPU_CMD = 0x58000000;
    while (IPU_BUSY) {
        ;
    }
    IPU_in_FIFO = D_003FC860[0];
    IPU_in_FIFO = D_003FC860[1];
    IPU_CMD = 0x60000000;
    while (IPU_BUSY) {
        ;
    }
    IPU_CMD = 0x90000000;
    while (IPU_BUSY) {
        ;
    }
    IPU_CTRL = IPU_CTRL_RST;
    while (IPU_BUSY) {
        ;
    }
    IPU_CMD = 0;
    while (IPU_BUSY) {
        ;
    }
}
