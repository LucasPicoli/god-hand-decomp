/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

extern Sint32 Obj34D8_SetGlobalEE0B8_IfField48(void *hn);

__attribute__((section(".text.SFD_SetVideoPts")))
Sint32 SFD_SetVideoPts(SftimHn *hn, void *ptr, Sint32 n)
{
    if (ptr == 0 || n <= 0) return 0;
    if (Obj34D8_SetGlobalEE0B8_IfField48(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000165);
    }
    sfpts_SetupPtsQue(&hn->track[1].buf.ptsQue, ptr, n);
    return 0;
}
