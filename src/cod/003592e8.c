/* cygnus-2.96 matched TU. */
#include "godhand/sfpts.h"

/* cygnus-2.96 matched TU. */

typedef signed char  Sint8;
typedef signed int   Sint32;

extern Sint32 Obj34D8_SetGlobalEE0B8_IfField48(void *hn);


__attribute__((section(".text.SFD_SetVideoPts")))
Sint32 SFD_SetVideoPts(void *sfd, void *ptr, Sint32 n)
{
    if (ptr == 0 || n <= 0) return 0;
    if (Obj34D8_SetGlobalEE0B8_IfField48(sfd) != 0) {
        return SFLIB_SetErr(0, 0xFF000165);
    }
    /* (SfptsQue *), (Sint8 *): track 1's queue, at byte 0x13BC of the handle */
    sfpts_SetupPtsQue((SfptsQue *)((Sint8 *)sfd + 0x13BC), ptr, n);
    return 0;
}
