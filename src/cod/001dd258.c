/* SN ProDG ee-gcc 2.95.3 matched TU. */

#include "godhand/CustomIDWork.h"
#include "godhand/ColiseumEmDisp.h"

extern void CustomIDWork_SetDisp(CustomIDWork *self, int show);
extern struct T32 D_0042B5B0;
extern int CustomIDWork_SetNumber(int a0, int a1);

/* a0 is the poker table, which Poker.h types (Poker, with CustomIDWork elem[POKER_ELEM_NUM] at
 * 0x60). It stays char * because its callers hold the table untyped: func_001DE5F8 and
 * func_001DE858 in 001de4f8.c as char *, and 00126770.c, 0014e5d0.c and 00150608.c as other
 * types. Typing them is a follow-up. */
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

struct T32 { int v[8]; };


__attribute__((section(".text.SetCustomIDNumberIndexed_1DD648")))
int SetCustomIDNumberIndexed_1DD648(int a0, unsigned int a1, int a2) {
    unsigned int i = a1 & 0xFFFF;
    if (i < 8) {
        struct T32 buf;
        int t;
        buf = D_0042B5B0;
        t = buf.v[i] * 0x7C + 0x60;
        return CustomIDWork_SetNumber(a0 + t, a2);
    }
}
