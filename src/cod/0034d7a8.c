/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/mwsfd.h"

extern int SFH_IsExistStmId(void *h, unsigned char id, int *out);
extern int Obj34D8_SetGlobalEE0B8_IfField48(void *hn);
extern int SFTIM_GetTimeSub(void *hn, void *a1, void *a2);

__attribute__((section(".text.sfhds_AnlyUsedStmid")))
int sfhds_AnlyUsedStmid(void *h, int from, int to)
{
    int exist;
    int i;

    for (i = from; i <= to; i++) {
        if (SFH_IsExistStmId(h, i, &exist) != 0) {
            if (exist != 0) return i;
        }
    }
    return 0;
}

__attribute__((section(".text.SFD_GetTime")))
int SFD_GetTime(SftimHn *hn, int *time, int *tunit)
{
    if (Obj34D8_SetGlobalEE0B8_IfField48(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000121);
    }
    return SFTIM_GetTimeSub(hn, time, tunit);
}
