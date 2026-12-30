/* ee-2.9-991111 matched TU. */
#include "godhand/criStm.h"
#include "godhand/libpad.h"

/* ee-2.9-991111 */

__attribute__((section(".text.scePadRead")))
int scePadRead(int port, int slot, unsigned char *data)
{
    unsigned char buf[0x80];

    if (D_0077C110[port][slot].open == 0)
        return 0;
    /* (PadData *): buf is read by raw offset below */
    scePadGetDmaStr(port, slot, (PadData *)buf);
    func_003A5148(data, buf, *(int *)(buf + 0x60));
    return *(int *)(buf + 0x60);
}
