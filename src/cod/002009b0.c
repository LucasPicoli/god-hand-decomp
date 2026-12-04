/* sn-2.95.3-136 matched TU. */
#include "godhand/sndTiming.h"
#include "godhand/gameWork.h"

typedef struct {
    char b[24];
} T24;

__attribute__((section(".text.SetField_1C_2009B0")))
void SetField_1C_2009B0(char *dst, char *src) {
    *(T24 *)(dst + 0x1C) = *(T24 *)src;
}

/* sn-2.95.3-136 | as sn */
typedef struct {
    char b[8];
} T8;



__attribute__((section(".text.func_002BF800")))
void func_002BF800(char *p)
{
    /* one 8-byte ldl/ldr + sdl/sdr copy of flags5D8 and pad5DC, as retail does */
    *(T8 *)&D_00747A78 = *(T8 *)(p + 0x74);
}

__attribute__((section(".text.SdeSystemVolGet")))
void SdeSystemVolGet(SndSystemVol *dst) {
    *dst = D_0076A7B8;
}
