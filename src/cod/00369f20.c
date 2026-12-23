/* cygnus-2.96 matched TU. */
#include "godhand/MpvHandle.h"

__attribute__((section(".text.MPVERR_SetCode")))
int MPVERR_SetCode(MpvHandle *hn, int code) {
    if (hn == 0) {
        func_00369F70(&D_003F1AA0, code);
    } else {
        func_00369F70(&hn->err, code);
    }
    return code;
}
