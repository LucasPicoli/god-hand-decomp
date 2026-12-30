/* sn-2.95.3-136: CustomID panel helpers (offset slides, scale/colour pulses on 0x7C-byte works at +0x60). */
#include "godhand/CustomIDPanel.h"

__attribute__((section(".text.func_001DE5F8")))
void func_001DE5F8(char *self, unsigned char sel, unsigned char mode)
{
    CustomIDSlotTbl8 ids;
    unsigned int i;

    if (sel < 8) {
        ids = D_0042B678;
        for (i = 0; i < 8; i++)
            SetCustomIDDispOneOrAll_1DD258(self, ids.w[i], 0);
        SetCustomIDDispOneOrAll_1DD258(self, 0x3E, 0);
        SetCustomIDDispOneOrAll_1DD258(self, 0x47, 0);
        /* the panel has no record type yet; the CustomIDWork at 0x1E68 is one of its elements */
        switch (mode) {
        default:
        case 0:
            CustomIDWork_SetOffsetPosX((CustomIDWork *)(self + 0x1E68), -0x1C2);
            break;
        case 1:
            CustomIDWork_SetOffsetPosX((CustomIDWork *)(self + 0x1E68), 0);
            SetCustomIDDispOneOrAll_1DD258(self, ids.w[sel], 1);
            SetCustomIDDispOneOrAll_1DD258(self, 0x3E, 1);
            SetCustomIDDispOneOrAll_1DD258(self, 0x47, 1);
            break;
        case 2:
            CustomIDWork_SetMoveOffsetPosX((CustomIDWork *)(self + 0x1E68), -0x1C2, 0, 0xA);
            SetCustomIDDispOneOrAll_1DD258(self, ids.w[sel], 1);
            SetCustomIDDispOneOrAll_1DD258(self, 0x3E, 1);
            SetCustomIDDispOneOrAll_1DD258(self, 0x47, 1);
            break;
        case 3:
            CustomIDWork_SetMoveOffsetPosX((CustomIDWork *)(self + 0x1E68), 0, 0x1C2, 0xA);
            SetCustomIDDispOneOrAll_1DD258(self, ids.w[sel], 1);
            SetCustomIDDispOneOrAll_1DD258(self, 0x3E, 1);
            SetCustomIDDispOneOrAll_1DD258(self, 0x47, 1);
            break;
        }
    }
}

__attribute__((section(".text.func_001DE858")))
void func_001DE858(char *self, unsigned char sel)
{
    CustomIDSlotTbl8 ids;
    unsigned int i;
    CustomIDColor hi, from, to;

    ids = D_0042B698;
    /* the panel is untyped: CustomIDWorks from 0x60, the selection cursor's at 0xDF0 */
    for (i = 0; i < 8; i++)
        CustomIDWork_ResetColorAnim((CustomIDWork *)(self + (ids.w[i] * 0x7C + 0x60)));
    CustomIDWork_ResetColorAnim((CustomIDWork *)(self + 0xDF0));
    CustomIDWork_SetOffsetPosY((CustomIDWork *)(self + 0xDF0), 0);
    SetCustomIDDispOneOrAll_1DD258(self, 0x1C, 0);
    if (sel < 8) {
        hi.r = 0xE1; hi.g = 0x51; hi.b = 0x13; hi.a = 0x80;
        /* the panel has no record type yet; its 0x7C-byte CustomIDWorks start at 0x60 */
        CustomIDWork_SetColorAnimNormal_2D6898((CustomIDWork *)(self + (ids.w[sel] * 0x7C + 0x60)),
                                               COL_FROM_WORD(*(unsigned int *)&hi), 1);
        from.r = 0x60; from.g = 0x60; from.b = 0x60; from.a = 0x50;
        to.r = 0xA0; to.g = 0xA0; to.b = 0xA0; to.a = 0x80;
        /* the CustomIDWork at 0xDF0 is the selection cursor, also untyped */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)(self + 0xDF0),
                                     COL_FROM_WORD(*(unsigned int *)&from),
                                     COL_FROM_WORD(*(unsigned int *)&to), 3);
        CustomIDWork_SetOffsetPosY((CustomIDWork *)(self + 0xDF0), sel * 17);
        SetCustomIDDispOneOrAll_1DD258(self, 0x1C, 1);
    }
}

