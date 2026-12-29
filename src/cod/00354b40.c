/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Clears the picture user data area: the first two buffers (0x354B58-0x354B68), then the other
 * sixteen in a loop (0x354B70). */
__attribute__((section(".text.sfmpv_InitPicUsr")))
void sfmpv_InitPicUsr(SfdUsrRec *usr)
{
    int i;

    usr->base = 0;
    usr->num = 0;
    usr->size = 0;
    usr->buf[0].buf = 0;
    usr->buf[0].len = 0;
    usr->buf[1].buf = 0;
    usr->buf[1].len = 0;
    for (i = 0; i < SFD_USR_NUM - 2; i++) {
        usr->buf[i + 2].buf = 0;
        usr->buf[i + 2].len = 0;
    }
}
