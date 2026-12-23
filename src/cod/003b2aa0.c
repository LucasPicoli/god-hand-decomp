/* ee-2.9-991111 matched TU. */
#include "godhand/sif.h"

extern void sceSifExitCmd(void);
__attribute__((section(".text.sceSifExitRpc")))
void sceSifExitRpc(void){ sceSifExitCmd(); D_003FAE54 = 0; }
