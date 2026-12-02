/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/vu0.h"

extern void SetField380Bit2000ForTag_1B7300(void *a0, int a1, int a2);
extern void func_001A34C0(char *a0, int a1, float *a2, float *a3, int groupIdx);

static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }
static __inline__ int getGroupFirst(int g) { return D_00427040[g].first; }
static __inline__ int getGroupNum(int g) { return D_00427040[g].num; }
/* idx shifted as unsigned, as retail does (srl); signed: 1 word off. */
static __inline__ void bit_set(unsigned int *bits, int idx)
{
    bits[(unsigned int)idx >> 5] |= 0x80000000u >> (idx & 0x1F);
}

/* Break a prop section: mark the layer broken, swap mesh visibility to layer|0x40,
 * scale the knock-back velocity (by 0.01 and 0.099999994 added to y while hitNew
 * is 1, else by 0.02), and launch each debris part of group groupIdx below
 * partNum. */
__attribute__((section(".text.func_001A3860")))
void func_001A3860(cOmPartBreak *self, int layer, int groupIdx)
{
    cVec vel;
    cVec rot;
    int i;

    bit_set(self->broken, layer);
    cOmBase_setMeshDispFromLayer(&self->base, layer, 0);
    cOmBase_setMeshDispFromLayer(&self->base, layer | 0x40, 1);
    SetField380Bit2000ForTag_1B7300(&self->base, layer, 0);
    SetField380Bit2000ForTag_1B7300(&self->base, layer | 0x40, 0);

    self->base.objFlags |= 0x10000;

    VU0_LQC2_SQC2_MEM(4, &vel, &self->base.knock);
    cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);

    if (self->hitNew == 1) {
        VU0_VSCALE_XYZ_MEM(&vel, 0, 0.01f);
        vel.y += 0.099999994f;
    } else {
        VU0_VSCALE_XYZ_MEM(&vel, 0, 0.02f);
    }

    /* The part-count test is != i, as retail has it; i < count: 3 words off.
     * groupIdx is passed on although func_001A34C0 doesn't read it: retail
     * sets it in $t0 (without it, 29 words off). */
    for (i = getGroupFirst(groupIdx);
         i < getGroupFirst(groupIdx) + getGroupNum(groupIdx) && getPartNum(&self->base) != i;
         i++) {
        func_001A34C0((char *)self, i, &vel.x, &rot.x, groupIdx);
    }
}
