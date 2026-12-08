/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/CustomIDWork.h"

extern void CustomIDWork_SetScaleAnimNormal(void *a0, int a1, float a2, float a3);
extern void CustomIDWork_SetDisp(void *a0, int a1);
extern int cSnd_SeCall(void *a0, int a1, short a2, int a3, int a4, int a5);
extern void Panel_hideIcons(void *a0);
extern int D_005CAFF0;

/* Set the three colour bytes of x to 0x80 one at a time and clear alpha; retail keeps every
 * step. */
#define GREY(x) \
    ((((((((x) & ~0x00FF0000) | 0x00800000) & ~0x0000FF00) | 0x00008000) & ~0x000000FF) \
      | 0x00000080) & ~0xFF000000)

/* Advance the panel's intro: step 0 fades in and shrinks the first icon into place; steps 1
 * and 2 swap to the next icon once the 0x34C timer runs out, step 3 to the last one (a sound
 * at 0xF while each waits); step 4 fades it out (sound at 0x14); step 5 hides the icons;
 * nothing while flag bit 0 is clear. */
__attribute__((section(".text.func_001ED848")))
void func_001ED848(void *a0) {
    char *s1 = (char *)a0;
    int c0, c1, c2, c3, c4, c5, c6, c7;

    long fl;
    unsigned int *flag;

    flag = (unsigned int *)s1;
    fl = *flag;
    if ((fl & 1) == 0) {
    } else {
        /* s1 has no record type yet: its CustomIDWorks sit at 0x60, 0xDC, 0x158 and 0x1D4 */
        switch (*(int *)(s1 + 0x348)) {
        case 0: {
            CustomIDWork *w0 = (CustomIDWork *)(s1 + 0x60);
            CustomIDWork_SetColorAnimNormal_2D68D8(w0, COL_FROM_WORD(GREY(c1)),
                                                   COL_FROM_WORD(GREY(c0) | 0x80000000), 0x14);
            CustomIDWork_SetScaleAnimNormal(w0, 0xA, 6.0f, 1.5f);
            CustomIDWork_SetDisp(w0, 1);
            *(int *)(s1 + 0x348) += 1;
            *(int *)(s1 + 0x34C) = 0x1E;
            break;
        }
        case 1:
            if (*(int *)(s1 + 0x34C) == 0) {
                CustomIDWork *w1;
                CustomIDWork_SetDisp(s1 + 0x60, 0);
                w1 = (CustomIDWork *)(s1 + 0xDC);
                CustomIDWork_SetColorAnimNormal_2D68D8(w1, COL_FROM_WORD(GREY(c2)),
                                                       COL_FROM_WORD(GREY(c3) | 0x80000000), 0x14);
                CustomIDWork_SetScaleAnimNormal(w1, 0xA, 6.0f, 1.5f);
                CustomIDWork_SetDisp(w1, 1);
                *(int *)(s1 + 0x348) += 1;
                *(int *)(s1 + 0x34C) = 0x1E;
            } else {
                if (*(int *)(s1 + 0x34C) == 0xF) {
                    cSnd_SeCall(&D_005FEE00, 2, 0xB0, D_005CAFF0 + 0x210, 0, 0);
                }
                *(int *)(s1 + 0x34C) -= 1;
            }
            break;
        case 2:
            if (*(int *)(s1 + 0x34C) == 0) {
                CustomIDWork *w2;
                CustomIDWork_SetDisp(s1 + 0xDC, 0);
                w2 = (CustomIDWork *)(s1 + 0x158);
                CustomIDWork_SetColorAnimNormal_2D68D8(w2, COL_FROM_WORD(GREY(c4)),
                                                       COL_FROM_WORD(GREY(c5) | 0x80000000), 0x14);
                CustomIDWork_SetScaleAnimNormal(w2, 0xA, 6.0f, 1.5f);
                CustomIDWork_SetDisp(w2, 1);
                *(int *)(s1 + 0x348) += 1;
                *(int *)(s1 + 0x34C) = 0x1E;
            } else {
                if (*(int *)(s1 + 0x34C) == 0xF) {
                    cSnd_SeCall(&D_005FEE00, 2, 0xB0, D_005CAFF0 + 0x210, 0, 0);
                }
                *(int *)(s1 + 0x34C) -= 1;
            }
            break;
        case 3:
            if (*(int *)(s1 + 0x34C) == 0) {
                CustomIDWork_SetDisp(s1 + 0x158, 0);
                CustomIDWork_SetDisp(s1 + 0x1D4, 1);
                *(int *)(s1 + 0x348) += 1;
                *(int *)(s1 + 0x34C) = 0x1E;
            } else {
                if (*(int *)(s1 + 0x34C) == 0xF) {
                    cSnd_SeCall(&D_005FEE00, 2, 0xB0, D_005CAFF0 + 0x210, 0, 0);
                }
                *(int *)(s1 + 0x34C) -= 1;
            }
            break;
        case 4:
            if (*(int *)(s1 + 0x34C) == 0) {
                CustomIDWork_SetColorAnimNormal_2D68D8((CustomIDWork *)(s1 + 0x1D4),
                                                       COL_FROM_WORD(GREY(c6) | 0x80000000),
                                                       COL_FROM_WORD(GREY(c7)), 0xA);
                *(int *)(s1 + 0x348) += 1;
                *(int *)(s1 + 0x34C) = 0xA;
            } else {
                if (*(int *)(s1 + 0x34C) == 0x14) {
                    cSnd_SeCall(&D_005FEE00, 2, 0xB1, D_005CAFF0 + 0x210, 0, 0);
                }
                *(int *)(s1 + 0x34C) -= 1;
            }
            break;
        case 5:
            if (*(int *)(s1 + 0x34C) == 0) {
                Panel_hideIcons(s1);
            } else {
                *(int *)(s1 + 0x34C) -= 1;
            }
            break;
        }
    }
}
