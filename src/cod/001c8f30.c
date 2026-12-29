/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDManager.h"
#include "godhand/globals.h"
#include "godhand/drawQueue.h"

extern void __unpack_f(float *, int *);
extern int D_007476B0;
extern void func_0014FF00(int a0, int a1, int a2, int a3);
extern void func_002B6400(void *a0);
extern int D_007858B8;
extern unsigned char D_00785878[];
extern void GetOrInitGlobal785878_1B8058(void);
extern void SetField_0_4_8_31EEA8(void *a0, void *a1, void *a2);
extern int D_007479F4;

__attribute__((section(".text.fptoui")))
unsigned int fptoui(float f12) {
    float fv; int s[4]; int tag; int a0;
    fv = f12;
    __unpack_f(&fv, s);
    tag = s[0];
    if ((tag ^ 2) == 0) return 0;
    if ((unsigned int)tag < 2) return 0;
    if (s[1] != 0) return 0;
    if ((tag ^ 4) == 0) return 0xFFFFFFFFU;
    a0 = s[2];
    if (a0 < 0) return 0;
    if (a0 >= 0x20) return 0xFFFFFFFFU;
    if (a0 < 0x1F) return (unsigned int)s[3] >> (0x1E - a0);
    return s[3] << (a0 - 0x1E);
}

__attribute__((section(".text.func_0031A600")))
void func_0031A600(void *queue, int kind, int prio, void *packet) {
    if (kind < 0xA) {
        /* casts: the queue is read as bytes; the packet is passed on as an int */
        func_0014FF00(*(int *)((char *)queue + (((D_007476B0 & 1) << 2) + (kind << 3)) + 0xB00),
                      prio, (int)packet, (int)packet);
    }
}

__attribute__((section(".text.func_002B6230")))
void func_002B6230(char *a0, float *a1) {
    float *v0;
    func_002B6400(a0);
    v0 = (float *)(a0 + 0x30);
    if (v0 != a1) {
        *(float *)(a0 + 0x30) = a1[0];
        v0[1] = a1[1];
        v0[2] = a1[2];
    }
}

__attribute__((section(".text.func_001C8F30")))
void *func_001C8F30(void)
{
	if (D_007858B8 == 0) {
		GetOrInitGlobal785878_1B8058();
		SetField_0_4_8_31EEA8(&D_007858B8, D_00429E90, D_00785878);
	}
	return &D_007858B8;
}

extern int D_007479F4;           /* address of the default id table */
/* Address of entry idx in the tex table of a slot. Falls back to entry 2 of the
   default table when the slot is 0x21, idx is 0, or the table is missing or too short;
   0 when the entry is empty. */
__attribute__((section(".text.cIDManager_getTexAddr")))
void *cIDManager_getTexAddr(cIDManager *self, int slot, unsigned int idx)
{
	int *tbl;
	int off, r;

	if (slot != 0x21)
		goto work;
common:
	return (void *)(*(int *)((char *)D_007479F4 + 0x8) + D_007479F4);
work:
	if (idx == 0)
		goto common;
	tbl = self->pair[slot].tex;
	if (tbl == 0)
		goto common;
	if ((unsigned int)tbl[0] < idx)
		goto common;
	off = tbl[idx];
	/* Summed as ints: (char *)tbl + off swaps the addu's operands (1 word off). */
	r = off + (int)tbl;
	if (off == 0)
		r = 0;
	return (void *)r;
}
