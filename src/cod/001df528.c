/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/PanelObj.h"
#include "godhand/CustomIDWork.h"
#include "godhand/CustomIDPanel.h"

extern void func_001DEE60(void *a0, int a1, int a2);

/* sn-2.95.3-136 matched TU. */






typedef struct { int w[3]; } T12_1DF528;


__attribute__((section(".text.func_001DF528")))
void func_001DF528(char *s3, unsigned char idx, unsigned short mode) {
    T12_1DF528 arr;
    unsigned int i;
    int c6;
    int c7;

    if (idx < 3) {
        arr = *(T12_1DF528 *)D_0042B6B8;
        for (i = 0; i < 3; i++) {
            func_001DEE60(s3, arr.w[i], 0);
        }
        switch (mode) {
        default:
        case 0:
            /* (CustomIDWork *): the CustomIDWork at arr.w[idx] * 0x7C + 0x60 */
            CustomIDWork_SetOffsetPosX((CustomIDWork *)(s3 + (arr.w[idx] * 0x7C + 0x60)), -0x1C2);
            break;
        case 1:
            /* (CustomIDWork *): the CustomIDWork at arr.w[idx] * 0x7C + 0x60 */
            CustomIDWork_SetOffsetPosX((CustomIDWork *)(s3 + (arr.w[idx] * 0x7C + 0x60)), 0);
            func_001DEE60(s3, arr.w[idx], 1);
            break;
        case 2:
            /* (CustomIDWork *): the CustomIDWork at arr.w[idx] * 0x7C + 0x60 */
            CustomIDWork_SetMoveOffsetPosX((CustomIDWork *)(s3 + (arr.w[idx] * 0x7C + 0x60)),
                -0x1C2, 0, 0xA);
            func_001DEE60(s3, arr.w[idx], 1);
            break;
        case 3:
            /* (CustomIDWork *): the CustomIDWork at arr.w[idx] * 0x7C + 0x60 */
            CustomIDWork_SetMoveOffsetPosX((CustomIDWork *)(s3 + (arr.w[idx] * 0x7C + 0x60)), 0,
                0x1C2, 0xA);
            func_001DEE60(s3, arr.w[idx], 1);
            break;
        case 4: {
            CustomIDWork *q;
            {
            int ca = (((((((c6 & ~0x00FF0000) | 0x00800000) & ~0x0000FF00) | 0x00008000) & ~0x000000FF) | 0x00000080) & ~0xFF000000);
            int cb = (((((((c7 & ~0x00FF0000) | 0x00800000) & ~0x0000FF00) | 0x00008000) & ~0x000000FF) | 0x00000080) & ~0xFF000000) | 0x80000000;
            /* the panel has no record type yet; its 0x7C-byte CustomIDWorks start at 0x60 */
            q = (CustomIDWork *)(s3 + (arr.w[idx] * 0x7C + 0x60));
            CustomIDWork_SetColorAnimNormal_2D68D8(q, COL_FROM_WORD(ca), COL_FROM_WORD(cb), 8);
            }
            /* (CustomIDWork *): the CustomIDWork at arr.w[idx] * 0x7C + 0x60 */
            CustomIDWork_SetOffsetPosX((CustomIDWork *)(s3 + (arr.w[idx] * 0x7C + 0x60)), 0);
            func_001DEE60(s3, arr.w[idx], 1);
            break;
        }
        }
    }
}
