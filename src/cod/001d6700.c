/* sn-2.95.3-136 matched TU. */
#include "godhand/CustomIDWork.h"
#include "godhand/CustomIDPanel.h"

extern void SetFlagOnEntries7C_1D51B8(void *a0, int a1, int a2);

/* sn-2.95.3-136 matched TU. */






__attribute__((section(".text.func_001D6700")))
void func_001D6700(void *a0, int a1, int a2, int a3) {
    char *s0 = (char *)a0;
    switch (a1 & 0xFFFF) {
    default:
    case 0:
        /* (CustomIDWork *): the CustomIDWork at 0xB84 */
        CustomIDWork_SetOffsetPosX((CustomIDWork *)(s0 + 0xB84), -0x1C2);
        SetFlagOnEntries7C_1D51B8(s0, 0x17, 0);
        break;
    case 1:
        /* (CustomIDWork *): the CustomIDWork at 0xB84 */
        CustomIDWork_SetOffsetPosX((CustomIDWork *)(s0 + 0xB84), 0);
        SetFlagOnEntries7C_1D51B8(s0, 0x17, 1);
        break;
    case 2:
        /* (CustomIDWork *): the CustomIDWork at 0xB84 */
        CustomIDWork_SetMoveOffsetPosX((CustomIDWork *)(s0 + 0xB84), -0x1C2, 0, 0x14);
        SetFlagOnEntries7C_1D51B8(s0, 0x17, 1);
        break;
    case 3:
        /* (CustomIDWork *): the CustomIDWork at 0xB84 */
        CustomIDWork_SetMoveOffsetPosX((CustomIDWork *)(s0 + 0xB84), 0, 0x1C2, 0x14);
        SetFlagOnEntries7C_1D51B8(s0, 0x17, 1);
        break;
    case 4: {
        /* the owner has no record type yet; its CustomIDWork sits at 0xB84 */
        CustomIDWork *p = (CustomIDWork *)(s0 + 0xB84);
        CustomIDWork_SetColorAnimNormal_2D68D8(p,
            COL_FROM_WORD((((((((a3 & ~0x00FF0000) | 0x00800000) & ~0x0000FF00) | 0x00008000)
                             & ~0x000000FF) | 0x00000080) & ~0xFF000000)),
            COL_FROM_WORD((((((((a2 & ~0x00FF0000) | 0x00800000) & ~0x0000FF00) | 0x00008000)
                             & ~0x000000FF) | 0x00000080) & ~0xFF000000) | 0x80000000),
            8);
        CustomIDWork_SetOffsetPosX(p, 0);
        SetFlagOnEntries7C_1D51B8(s0, 0x17, 1);
        break;
    }
    }
}
