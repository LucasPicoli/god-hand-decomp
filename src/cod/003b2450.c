/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"

extern int RemoveDmacHandler(int chan, int hid);
__attribute__((section(".text.sceSifExitCmd")))
void sceSifExitCmd(void)
{ func_003B07A8(5); RemoveDmacHandler(5, D_0077E514); D_003FAE50 = 0; }
