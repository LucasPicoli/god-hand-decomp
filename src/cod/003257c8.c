/* cygnus-2.96 matched TU. */
#include "godhand/adxmThread.h"

/* Set six flags to 1 (0x3257FC..0x325814): the stop requests that the four server threads poll
 * (adxm_safe_proc, adxm_vsync_proc, adxm_fs_proc, adxm_mwidle_proc), and two (D_003C8168,
 * D_003C81A8) that no other retail code uses. ADXM_ShutdownThrd calls it first, then the four
 * functions that wait for each thread's acknowledge flag. */
__attribute__((section(".text.func_003257C8")))
void func_003257C8(void)
{
    D_003C8158 = 1;
    D_003C8168 = 1;
    D_003C8178 = 1;
    D_003C8188 = 1;
    D_003C8198 = 1;
    D_003C81A8 = 1;
}
