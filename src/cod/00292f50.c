/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/rand.h"
#include "godhand/globals.h"

__attribute__((section(".text.fRand1_1")))
float fRand1_1(void) {
    float f = Rand_nextFloat() - 0.5f;
    return f + f;
}
