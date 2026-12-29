/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Set up the picture user data area over buf: num and size, and a buffer pointer every size bytes
 * with its length cleared, for two buffers and then up to 16 more. A 0 buf, num or size clears the
 * area instead. Returns 0, or the error code SFLIB_SetErr returns when num is below
 * hn->prm.nfrm + 4. */
__attribute__((section(".text.func_00350528")))
int func_00350528(SftimHn *hn, unsigned char *buf, int num, int size)
{
    SfdUsrRec *usr = &hn->mpv.work->usrRec;
    int i;

    if (buf == 0 || num == 0 || size == 0) {
        sfmpv_InitPicUsr(usr);
        return 0;
    }
    if (num < hn->prm.nfrm + 4)
        return SFLIB_SetErr(hn, 0xFF000F1D);
    usr->base = buf;
    usr->num = num;
    usr->size = size;
    usr->buf[0].buf = buf;
    usr->buf[0].len = 0;
    buf += size;
    usr->buf[1].buf = buf;
    usr->buf[1].len = 0;
    buf += size;
    num -= 2;
    for (i = 0; i < (num <= SFD_USR_NUM - 2 ? num : SFD_USR_NUM - 2); i++) {
        usr->buf[i + 2].buf = buf;
        usr->buf[i + 2].len = 0;
        buf += size;
    }
    return 0;
}
