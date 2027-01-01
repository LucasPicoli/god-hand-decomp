/* sn-2.95.3-136 matched TU. */
#include "godhand/Slot1.h"
#include "godhand/Slot2.h"
#include "godhand/cCamManager.h"
#include "godhand/PanelObj.h"
#include "godhand/CustomIDWork.h"
#include "godhand/CustomIDPanel.h"

extern int cCamManager_setSubScrCamera();

/* clone */


__attribute__((section(".text.func_001DEE20")))
void func_001DEE20(void *a0)
{
    PanelObj *self = a0;

    cIDBase_trans(&self->id);
}

/* clone */


__attribute__((section(".text.func_001DEE40")))
void func_001DEE40(PanelObj *self, int number) { CustomIDWork_SetNumber(&self->elem[15], number); }

/* clone */



__attribute__((section(".text.func_001DF048")))
void func_001DF048(void *a0, int a1, int a2)
{
    if (a1) {
        int b;
        int x = (((((((b & ~0xFF) | 0x60) & ~0xFF00) | 0x6000) & ~0xFF0000) | 0x600000) & ~0xFF000000) | 0x50000000;
        int y = (((((((a2 & ~0xFF) | 0xA0) & ~0xFF00) | 0xA000) & ~0xFF0000) | 0xA00000) & ~0xFF000000) | 0x80000000;
        /* a0 has no record type yet; its CustomIDWork sits at 0x158 */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x158), COL_FROM_WORD(x),
                                     COL_FROM_WORD(y), 3);
    } else {
        /* (CustomIDWork *): the same record */
        CustomIDWork_ResetColorAnim((CustomIDWork *)((char *)a0 + 0x158));
    }
}

/* clone */



__attribute__((section(".text.func_001DF0F0")))
void func_001DF0F0(void *a0, int a1, int a2)
{
    if (a1) {
        int b;
        int x = (((((((b & ~0xFF) | 0x60) & ~0xFF00) | 0x6000) & ~0xFF0000) | 0x600000) & ~0xFF000000) | 0x50000000;
        int y = (((((((a2 & ~0xFF) | 0xA0) & ~0xFF00) | 0xA000) & ~0xFF0000) | 0xA00000) & ~0xFF000000) | 0x80000000;
        /* a0 has no record type yet; its CustomIDWork sits at 0x250 */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x250), COL_FROM_WORD(x),
                                     COL_FROM_WORD(y), 3);
    } else {
        /* (CustomIDWork *): the same record */
        CustomIDWork_ResetColorAnim((CustomIDWork *)((char *)a0 + 0x250));
    }
}

/* clone */



__attribute__((section(".text.func_001E32E8")))
void func_001E32E8(Slot1 *self, float *a1, float *a2) {
    int a0 = (int)self;    /* the body works on the address */
    float *dst1;
    float *dst2;

    cCamManager_setSubScrCamera(&D_00463050, 0);
    *(int *)(a0 + 0x498) = (int)&D_00463050.subScr;
    dst1 = &D_00463050.subScr.eye.x;
    if (a1 != dst1) {
        dst1[0] = a1[0];
        dst1[1] = a1[1];
        dst1[2] = a1[2];
    }
    dst2 = (float *)(*(int *)(a0 + 0x498) + 0x200);
    if (dst2 != a2) {
        dst2[0] = a2[0];
        dst2[1] = a2[1];
        dst2[2] = a2[2];
    }
}

/* clone */



__attribute__((section(".text.func_001E3388")))
void func_001E3388(void *self) {
    cCamManager_setPlCamera(&D_00463050, 0);
}

/* clone */



/* Slot2 camera set-up: switch to the sub-screen camera, remember its record
 * and copy the two view positions into it. */
__attribute__((section(".text.func_001E6870")))
void func_001E6870(Slot2 *self, float *eye, float *at) {
    float *dst1;
    float *dst2;

    cCamManager_setSubScrCamera(&D_00463050, 0);
    self->camera = (int)&D_00463050.subScr;
    dst1 = &D_00463050.subScr.eye.x;
    if (eye != dst1) {
        dst1[0] = eye[0];
        dst1[1] = eye[1];
        dst1[2] = eye[2];
    }
    dst2 = (float *)(self->camera + 0x200);
    if (dst2 != at) {
        dst2[0] = at[0];
        dst2[1] = at[1];
        dst2[2] = at[2];
    }
}

/* clone */



/* Back to the player camera. self is not read; Slot2_Execute passes it (0x1E4CB4). */
__attribute__((section(".text.func_001E6910")))
void func_001E6910(Slot2 *self) {
    cCamManager_setPlCamera(&D_00463050, 0);
}

/* clone */


__attribute__((section(".text.func_001E7470")))
void func_001E7470(char *a0, int a1, int a2)
{
	char *p;
	int i;

	if (a2 != 0) {
		if (a1 == 0xA) {
			p = a0 + 0x50;
			for (i = 0x9; i >= 0; i--) {
				/* (CustomIDWork *): p is a char * here, for its raw offsets */
				CustomIDWork_SetDisp((CustomIDWork *)p, 1);
				p += 0x7C;
			}
		} else {
			/* (CustomIDWork *): the CustomIDWork at a1 * 0x7C + 0x50 */
			CustomIDWork_SetDisp((CustomIDWork *)(a0 + (a1 * 0x7C + 0x50)), 1);
		}
	} else {
		if (a1 == 0xA) {
			p = a0 + 0x50;
			for (i = 0x9; i >= 0; i--) {
				/* (CustomIDWork *): p is a char * here, for its raw offsets */
				CustomIDWork_SetDisp((CustomIDWork *)p, 0);
				p += 0x7C;
			}
		} else {
			/* (CustomIDWork *): the CustomIDWork at a1 * 0x7C + 0x50 */
			CustomIDWork_SetDisp((CustomIDWork *)(a0 + (a1 * 0x7C + 0x50)), 0);
		}
	}
}

/* clone */


__attribute__((section(".text.func_001E7538")))
void func_001E7538(char *a0, int a1, int a2)
{
	char *p;
	int i;

	if (a2 != 0) {
		if (a1 == 0x2) {
			p = a0 + 0x580;
			for (i = 0x1; i >= 0; i--) {
				/* (CustomIDWork *): p is a char * here, for its raw offsets */
				CustomIDWork_SetDisp((CustomIDWork *)p, 1);
				p += 0x7C;
			}
		} else {
			/* (CustomIDWork *): the CustomIDWork at a1 * 0x7C + 0x580 */
			CustomIDWork_SetDisp((CustomIDWork *)(a0 + (a1 * 0x7C + 0x580)), 1);
		}
	} else {
		if (a1 == 0x2) {
			p = a0 + 0x580;
			for (i = 0x1; i >= 0; i--) {
				/* (CustomIDWork *): p is a char * here, for its raw offsets */
				CustomIDWork_SetDisp((CustomIDWork *)p, 0);
				p += 0x7C;
			}
		} else {
			/* (CustomIDWork *): the CustomIDWork at a1 * 0x7C + 0x580 */
			CustomIDWork_SetDisp((CustomIDWork *)(a0 + (a1 * 0x7C + 0x580)), 0);
		}
	}
}
