/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/newlibString.h"

/* ee-2.9-991111 */

__attribute__((section(".text.sceSifLoadFileReset")))
int sceSifLoadFileReset(void)
{
    D_003FAEF8 = -1;
    func_003A52F0(D_00781BA8, 0, 4);
    return 0;
}
