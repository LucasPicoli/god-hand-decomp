/* cygnus-2.96 matched TU. */
#include "godhand/sfdSys.h"

__attribute__((section(".text.UTY_MemcpyByte")))
void UTY_MemcpyByte(void *dst, const void *src, unsigned int n) {
    char *d = dst;
    const signed char *s = src;
    unsigned int r = n & 0x1F;
    if (r != 0) {
        do {
            *d++ = *(const unsigned char *)s++;
        } while (--r != 0);
    }
    n >>= 5;
    if (n == 0) {
        return;
    }
    do {
        int t0, t1, t2, t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[0] = t0; d[1] = t1; d[2] = t2; d[3] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[4] = t0; d[5] = t1; d[6] = t2; d[7] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[8] = t0; d[9] = t1; d[10] = t2; d[11] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[12] = t0; d[13] = t1; d[14] = t2; d[15] = t3;
        d += 0x10;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[0] = t0; d[1] = t1; d[2] = t2; d[3] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[4] = t0; d[5] = t1; d[6] = t2; d[7] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[8] = t0; d[9] = t1; d[10] = t2; d[11] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[12] = t0; d[13] = t1; d[14] = t2; d[15] = t3;
        d += 0x10;
    } while (--n != 0);
}

__attribute__((section(".text.NoOp_1BF2E8")))
void NoOp_1BF2E8(void) {
}
