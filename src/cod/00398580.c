/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/libcdvd.h"
#include "godhand/sif.h"

/* 0x00398580, 184 bytes, Sony SDK libcdvd: the end function sceCdRead gives its
 * RPC. Copies the two byte runs the IOP left in the record into the caller's buffers, writing each
 * byte through both the uncached and the given address, then runs _sceCd_cd_callback. */
__attribute__((section(".text._sceCd_cd_read_intr")))
void _sceCd_cd_read_intr(void *data)
{
    CdReadData *rd = UNCACHED(data);
    int i;

    /* each size is tested before its buffer is read, then again by the loop: without the two ifs,
     * 44 for 46 instructions; without buf and ubuf, 47 for 46 */
    if (rd->size1 > 0) {
        char *buf = rd->dst1;
        char *ubuf = UNCACHED(buf);

        for (i = 0; i < rd->size1; i++) {
            buf[i] = ubuf[i] = rd->data1[i];
        }
    }
    if (rd->size2 > 0) {
        char *buf = rd->dst2;
        char *ubuf = UNCACHED(buf);

        for (i = 0; i < rd->size2; i++) {
            buf[i] = ubuf[i] = rd->data2[i];
        }
    }
    _sceCd_cd_callback(&D_003F86A0);
}
