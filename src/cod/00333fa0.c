/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/adxInit.h"

extern void setDevName(int a0);

__attribute__((section(".text.htCiGetInterface")))
int htCiGetInterface(void) {
    D_003D9F68;
    htCiSetRootDir(0);
    setDevName(0);
    return (int)&D_003D9F78;
}
