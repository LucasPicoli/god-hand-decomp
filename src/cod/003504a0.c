/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"

extern int Obj34D8_SetGlobalEE0B8_IfField48(void *a0);

/* func_00350528, or error 0xFF000185 when the handle check fails. */
__attribute__((section(".text.SFD_SetPicUsrBuf")))
int SFD_SetPicUsrBuf(SftimHn *hn, unsigned char *buf, int num, int size) {
    if (Obj34D8_SetGlobalEE0B8_IfField48(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000185);
    }
    return func_00350528(hn, buf, num, size);
}
