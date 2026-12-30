/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"
#include "godhand/newlibStdio.h"

/* Give the decryption key of an ADX stream. All three are 0 below header version 4 or with flags
 * below 8; from 0x10 they are generated from the sample count; else they are the handle's, set to
 * the default first if all are 0. */
__attribute__((section(".text.func_0033D090")))
int func_0033D090(ADX_BASIC *adxb, Uint8 ver, Uint8 flags, Sint32 nsmpl, Sint16 *k0, Sint16 *km,
                  Sint16 *ka)
{
    char buf[16];

    if (ver < 4) {
        *k0 = 0;
        *km = 0;
        *ka = 0;
    } else if (flags >= 0x10) {
        func_003A6C58(buf, D_004568F8, nsmpl);
        SKG_GenerateKey(buf, 8, k0, km, ka);
    } else if (flags >= 8) {
        if (adxb->k0 == 0 && adxb->km == 0 && adxb->ka == 0) {
            adxb->k0 = D_003E9D54;
            adxb->km = D_003E9D56;
            adxb->ka = D_003E9D58;
        }
        *k0 = adxb->k0;
        *km = adxb->km;
        *ka = adxb->ka;
    } else {
        *k0 = 0;
        *km = 0;
        *ka = 0;
    }
    return 0;
}
