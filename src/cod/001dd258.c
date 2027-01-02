/* SN ProDG ee-gcc 2.95.3 matched TU. */

#include "godhand/CustomIDWork.h"
#include "godhand/ColiseumEmDisp.h"
#include "godhand/CustomIDPanel.h"

extern struct T32_1DD258 D_0042B5B0;

/* a0 is the poker table, which Poker.h types (Poker, with CustomIDWork elem[POKER_ELEM_NUM] at
 * 0x60). It stays char * because its callers hold the table as char *, void * or int. */
__attribute__((section(".text.SetCustomIDDispOneOrAll_1DD258")))
void SetCustomIDDispOneOrAll_1DD258(char *a0, int a1, int a2)
{
    int i;

    if (a2 != 0) {
        if (a1 == 0x4D) {
            for (i = 0; i < 0x4D; i++) {
                if (i != 0)
                    /* (CustomIDWork *): a0 is char *; this is the table's elem[i] */
                    CustomIDWork_SetDisp((CustomIDWork *)(a0 + 0x60 + i * 0x7C), 1);
            }
        } else if (a1 != 0) {
            /* (CustomIDWork *): a0 is char *; this is the table's elem[a1] */
            CustomIDWork_SetDisp((CustomIDWork *)(a0 + (a1 * 0x7C + 0x60)), 1);
        }
    } else {
        if (a1 == 0x4D) {
            for (i = 0; i < 0x4D; i++) {
                if (i != 0)
                    /* (CustomIDWork *): a0 is char *; this is the table's elem[i] */
                    CustomIDWork_SetDisp((CustomIDWork *)(a0 + 0x60 + i * 0x7C), 0);
            }
        } else if (a1 != 0) {
            /* (CustomIDWork *): a0 is char *; this is the table's elem[a1] */
            CustomIDWork_SetDisp((CustomIDWork *)(a0 + (a1 * 0x7C + 0x60)), 0);
        }
    }
}

__attribute__((section(".text.SetCustomIDDispOneOrAll_1F4778")))
void SetCustomIDDispOneOrAll_1F4778(ColiseumEmDisp *self, int id, int on)
{
    if (on != 0) {
        if (id == COLISEUMEM_ELEM_NUM) {
            CustomIDWork *work = self->elem;
            int n;
            for (n = COLISEUMEM_ELEM_NUM - 1; n >= 0; n--) {
                CustomIDWork_SetDisp(work, 1);
                work++;
            }
        } else {
            CustomIDWork_SetDisp(&self->elem[id], 1);
        }
    } else {
        if (id == COLISEUMEM_ELEM_NUM) {
            CustomIDWork *work = self->elem;
            int n;
            for (n = COLISEUMEM_ELEM_NUM - 1; n >= 0; n--) {
                CustomIDWork_SetDisp(work, 0);
                work++;
            }
        } else {
            CustomIDWork_SetDisp(&self->elem[id], 0);
        }
    }
}

struct T32_1DD258 { int v[8]; };


__attribute__((section(".text.SetCustomIDNumberIndexed_1DD648")))
void SetCustomIDNumberIndexed_1DD648(int a0, unsigned int a1, int a2) {
    unsigned int i = a1 & 0xFFFF;
    if (i < 8) {
        struct T32_1DD258 buf;
        int t;
        buf = D_0042B5B0;
        t = buf.v[i] * 0x7C + 0x60;
        /* (CustomIDWork *): a0 + t is the address of the record, as an int */
        CustomIDWork_SetNumber((CustomIDWork *)(a0 + t), a2);
    }
}
