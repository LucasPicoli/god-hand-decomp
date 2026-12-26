/* ee-2.9-991111 matched TU. */
#include "godhand/libpad.h"
#include "godhand/globals.h"

extern void func_003B1F28(const char *fmt, ...);
extern int sceSifCallRpc(void *cd, int rno, int mode, void *sbuf, int ssize, void *rbuf, int rsize,
                         void *efunc, void *epara);
extern void *func_003A52F0(void *dst, int c, int n);

/* Opens a pad on the caller's 64-byte aligned area of two DMA frames: resets both frames, asks the
 * IOP for the port (command 1) and fills in the slot's state. Returns the IOP's result, or 0 when
 * the area is not aligned, the port is already open or the RPC fails. With D_003F85CC set, the
 * first two also print a message. */
__attribute__((section(".text.scePadPortOpen")))
int scePadPortOpen(int port, int slot, void *data)
{
    PadData *p;
    PadCmd *cmd;
    int i;

    /* (unsigned int): the address, for the alignment test. */
    if (((unsigned int)data & 0x3F) != 0) {
        if (D_003F85CC != 0)
            func_003B1F28(D_0045E0A8, data);
        return 0;
    }
    if (D_0077C110[port][slot].open == 1) {
        if (D_003F85CC != 0)
            func_003B1F28(D_0045E0D8, port, slot);
        return 0;
    }
    p = data;
    for (i = 0; i < 2; i++) {
        p->frame = 0;
        p->state = 5;
        p->reqState = 2;
        p->unk67 = 0;
        func_003A52F0(p->data, 0xFF, 0x20);
        p->length = 0;
        p++;
    }
    D_0077C300.cmd = 1;
    D_0077C300.port = port;
    D_0077C300.slot = slot;
    /* (int): the RPC buffer holds the area's address as a word. */
    D_0077C300.b = (int)data;
    if (sceSifCallRpc(D_0077C0C0, 1, 0, &D_0077C300, 128, &D_0077C300, 128, 0, 0) < 0)
        return 0;
    cmd = &D_0077C200[port][slot];
    D_0077C110[port][slot].open = 1;
    /* (PadCmd **): the IOP returns a pointer in this word. Read as an int and cast, 3 words differ
     * (of 121). */
    D_0077C110[port][slot].iopCmd = *(PadCmd **)&D_0077C300.c;
    D_0077C110[port][slot].buf = data;
    D_0077C110[port][slot].cmd = cmd;
    cmd->count = 0;
    D_0077C110[port][slot].dmaid = 0;
    return D_0077C300.a;
}
