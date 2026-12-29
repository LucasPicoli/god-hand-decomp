#include "godhand/cCollisionScroll.h"
#include "godhand/cModel.h"

__attribute__((section(".text.FindAndForwardEntry_3059A8")))
int FindAndForwardEntry_3059A8(void *a0, int a1, void *a2) {
    int sp[4];
    int r;
    if (a1 == 5) {
        return 0;
    }
    r = func_003058D8(a0, a1);
    if (r != 0) {
        return func_00305858(r, a2);
    }
    getEffTypeString(sp, a1);
    return 0;
}

__attribute__((section(".text.ResetNodeData_3733C8")))
void ResetNodeData_3733C8(void *a0) {
    if (func_00373A50(a0) != 0) {
        if (func_00373B20(a0) == 1) {
            ClearSequenceNode_374318(a0);
        } else {
            FreeSequenceNode_373D48(a0);
        }
        func_003A52F0(a0, 0, 0x84);
    }
}

__attribute__((section(".text.ClearLinkedTarget_12CC00")))
void ClearLinkedTarget_12CC00(char *a0)
{
	char *p;

	p = *(char **)(a0 + 0x644);
	if (p != 0) {
		if ((*(int *)(a0 + 0x15F4) & 0x800000) == 0) {
			if (*(int *)(p + 0x564) == 0x26A) {
				KillEffect_306168(0, 0x79, 2);
			}
			KillEffect_306168(0, 0x61, 2);
			*(int *)(a0 + 0x644) = 0;
		}
	}
}

__attribute__((section(".text.ClearLinkedNodeList_12ECF0")))
void ClearLinkedNodeList_12ECF0(cCollisionScroll *self)
{
	cCollisionScrollSolid *p;
	cCollisionScrollSolid *next;
	const cVtEnt *vt;

	if (self->firstBody != 0) {
		do {
			p = self->firstBody;
			next = p->next;
			if (p != 0) {
				/* the casts: the table is untyped, and so are its methods; entry 1 is the
				 * destructor and its delta is in bytes */
				vt = (const cVtEnt *)p->vt;
				((void (*)(void *, int))vt[1].pfn)((char *)p + vt[1].delta, 3);
			}
			self->firstBody = next;
			self->bodyNum = self->bodyNum - 1;
		} while (next != 0);
	}
}

__attribute__((section(".text.MtxInitCoord")))
void MtxInitCoord(void *a0, int a1, int a2, int a3, int t0)
{
	unsigned char e;

	e = t0;
	MtxInitTransVec(a0);
	MtxMulRotVec(a0, a0, a2, e);
	MtxMulScaleVec(a0, a0, a3);
}
