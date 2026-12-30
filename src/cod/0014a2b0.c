#include "godhand/cModel.h"
#include "godhand/cEm00.h"
#include "godhand/cSnd.h"
#include "godhand/CustomIDPanel.h"

/* SN ProDG ee-gcc 2.95.3 matched TU. */

extern void MtxInitCoord(float *mtx, cVec *pos, cVec *rot, cVec *scale, int order);
extern void InitFields_1B6E90(void *a0);
extern int D_00429C80;

__attribute__((section(".text.cSnd_DieDemoStart")))
void cSnd_DieDemoStart(cSnd *self)
{
    cSndBgmNode *node;

    for (node = self->bgmHead; node != 0; node = node->next) {
        node->flags |= 0x10000;
        cSndBgmNode_FadeOut(node, 180.0f);
    }
    self->flagsB0 |= 0x100000;
    self->flagsAC |= 0x100000;
}

/* Rebuild the model's matrix from its position, rotation and scale, and keep
 * a copy of the scale the matrix was built with. Skipped when the owner builds
 * the matrix itself. */
__attribute__((section(".text.cModel_calcNullPart")))
void cModel_calcNullPart(cModel *self)
{
    cVec *scale;
    float *dst;

    if ((self->objFlags & CMODEL_F_NO_CALC) != 0)
        return;

    scale = &self->scale;
    MtxInitCoord(self->mtx, self->pos, &self->rot, scale, self->rotOrder);

    dst = &self->scaleCalc.x;
    if (dst != &scale->x) {
        dst[0] = scale->x;
        dst[1] = scale->y;
        dst[2] = scale->z;
    }
}

__attribute__((section(".text.CheckSlotsShort2FEAndSetByte1864_262A10")))
int CheckSlotsShort2FEAndSetByte1864_262A10(cEm00 *self)
{
    char *t;

    t = *(char **)(*(char **)((char *)self + 0x670) + 0x34);
    if (t != 0 && *(unsigned short *)(t + 0x2FE) == 0x100) {
        *(char *)((char *)self + 0x1864) = 1;
        return 1;
    }
    t = *(char **)(*(char **)((char *)self + 0x678) + 0x34);
    if (t != 0 && *(unsigned short *)(t + 0x2FE) == 0x100) {
        *(char *)((char *)self + 0x1864) = 1;
        return 1;
    }
    t = *(char **)(*(char **)((char *)self + 0x680) + 0x34);
    if (t != 0 && *(unsigned short *)(t + 0x2FE) == 0x100) {
        *(char *)((char *)self + 0x1864) = 1;
        return 1;
    }
    t = *(char **)(*(char **)((char *)self + 0x688) + 0x34);
    if (t != 0 && *(unsigned short *)(t + 0x2FE) == 0x100) {
        *(char *)((char *)self + 0x1864) = 1;
        return 1;
    }
    return 0;
}

__attribute__((section(".text.SetFlagOnEntries7C_1D51B8")))
void SetFlagOnEntries7C_1D51B8(char *base, int idx, int flag) {
    int i;
    if (flag != 0) {
        if (idx == 0x2D) {
            for (i = 0; i < 0x2D; i++) {
                if (i != 0) {
                    /* (CustomIDWork *): the CustomIDWork at 0x60 + i * 0x7C */
                    CustomIDWork_SetDisp((CustomIDWork *)(base + 0x60 + i * 0x7C), 1);
                }
            }
        } else if (idx != 0) {
            /* (CustomIDWork *): the CustomIDWork at idx * 0x7C + 0x60 */
            CustomIDWork_SetDisp((CustomIDWork *)(base + (idx * 0x7C + 0x60)), 1);
        }
    } else {
        if (idx == 0x2D) {
            for (i = 0; i < 0x2D; i++) {
                if (i != 0) {
                    /* (CustomIDWork *): the CustomIDWork at 0x60 + i * 0x7C */
                    CustomIDWork_SetDisp((CustomIDWork *)(base + 0x60 + i * 0x7C), 0);
                }
            }
        } else if (idx != 0) {
            /* (CustomIDWork *): the CustomIDWork at idx * 0x7C + 0x60 */
            CustomIDWork_SetDisp((CustomIDWork *)(base + (idx * 0x7C + 0x60)), 0);
        }
    }
}

__attribute__((section(".text.InitVtable214_429C80_1C27E8")))
void *InitVtable214_429C80_1C27E8(void *a0) {
    InitFields_1B6E90(a0);
    *(int *)((char*)a0 + 0x214) = (int)&D_00429C80;
    return a0;
}
