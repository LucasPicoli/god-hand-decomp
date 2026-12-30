/* cygnus-2.96 matched TU. */
#include "godhand/mwsfd.h"
#include "godhand/sfdSys.h"

extern int Obj34D8_SetGlobalEE0B8_IfField48(void *hn);

__attribute__((section(".text.SFD_GetCond")))
int SFD_GetCond(SftimHn *hn, int id, int *out)
{
    if (!hn) {
        /* (int *): without a handle the conditions are read as words from defTbl */
        *out = ((int *)D_003EE0C0.defTbl)[id];
    } else if (Obj34D8_SetGlobalEE0B8_IfField48(hn)) {
        return SFLIB_SetErr(0, 0xFF000113U);
    } else {
        *out = GetArrayElemA0C_35A1C8(hn, id);
    }
    return 0;
}
