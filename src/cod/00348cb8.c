/* cygnus-2.96 matched TU. */
#include "godhand/mwsfd.h"

__attribute__((section(".text.MWSFSVR_CheckForceSvrBdr")))
int MWSFSVR_CheckForceSvrBdr(MwsfdHn *mw) {
    if (mw->forceSvrBdr == 1) {
        return mwsfsvr_ExecForceSvrBdr();
    }
    return 1;
}
