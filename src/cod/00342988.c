/* cygnus-2.96: MWADX_CreateCoreHn, allocate size - 0x1800 bytes and copy the trailing 0x1800 bytes of src there; hangs on failure. */
#include "godhand/adxPly.h"

__attribute__((section(".text.MWADX_CreateCoreHn")))
AdxPly *MWADX_CreateCoreHn(char *work, int size)
{
    int body = size - 0x1800;
    AdxPly *adxt = func_00329438(2, work, body);

    if (adxt == 0) {
        for (;;)
            ;
    }
    /* (int): the encoder's work area, passed as an address */
    func_003B9998(adxt, (int)(work + body), 0x1800);
    return adxt;
}
