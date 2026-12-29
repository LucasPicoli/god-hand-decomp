/* sn-2.95.3-136 matched TU. */

extern char *Getplayer(void);

extern int cSnd_SeFadeOut(void *a0, int a1, short a2);

#include "godhand/cSnd.h"
#include "godhand/vu0.h"
#include "godhand/cSescr.h"








typedef struct Blk16_2C8B68 {
    char b[0x10];
} Blk16_2C8B68;

__attribute__((section(".text.func_002C8B68")))
void func_002C8B68(char *a0)
{
    char *s0 = a0;
    char *s1 = s0 + 0x20;
    char buf[0x10];

    VU0_SQC2_VF0(buf, 0x0);
    /* casts: the record, the player's position and the buffer are untyped here */
    cSescr_At_ck((cSescr *)s0, *(cVec **)(Getplayer() + 0xF0), 1.5f, (cVec *)buf);
    switch (*(unsigned char *)(s0 + 0x13)) {
    case 0:
        if (*(unsigned char *)(s0 + 0xC) & 2) {
            *(unsigned char *)(s0 + 0x13) = 1;
        }
        break;
    case 1:
        if (*(unsigned short *)(s1 + 0xA) == 0) {
            /* cast: the request has no type here; 0x10 is its position */
            int r = cSnd_SeCall(&D_005FEE00, *(unsigned short *)(s1 + 0xC),
                                *(short *)(s1 + 0xE), (float *)(s1 + 0x10), 0x20000, 0);

            *(int *)(s0 + 0x14) = r;
            if (r == 0) {
                *(unsigned char *)(s0 + 0xC) = 0;
                break;
            }
        }
        *(unsigned char *)(s0 + 0x13) = 2;
        break;
    case 2:
        if ((*(unsigned char *)(s0 + 0xC) & 2) == 0) {
            *(unsigned char *)(s0 + 0x13) = 3;
            break;
        }
        if (*(unsigned short *)(s1 + 0xA) == 0) {
            char *q = cSnd_FindVoiceByHandle(&D_005FEE00, *(int *)(s0 + 0x14));

            if (q == 0) {
                *(unsigned char *)(s0 + 0x13) = 4;
                break;
            }
            *(Blk16_2C8B68 *)(q + 0x40) = *(Blk16_2C8B68 *)buf;
            *(short *)(q + 0x34) = (float)*(unsigned short *)(s0 + 0x10);
        }
        break;
    case 3:
        if (*(unsigned short *)(s1 + 0xA) == 0) {
            cSnd_SeFadeOut(&D_005FEE00, *(int *)(s0 + 0x14), 0x1E);
        }
        *(unsigned char *)(s0 + 0x13) = 4;
        /* fall through */
    case 4:
        *(int *)(s0 + 0x14) = 0;
        *(unsigned char *)(s0 + 0x13) = 0;
        break;
    }
}
