/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cVecType.h"
#include "godhand/fpu.h"

extern unsigned char D_00747A50[];

/* The item setters are helpers for the code they give: with the position and yaw conversions
 * written out in the function body, 67 for 69 instructions. */

/* Store coordinate k of item's position from v, in tenths of a unit. Retail converts in place
 * (0x1FB228); with plain (int) conversions here and in setYaw, 67 for 69 instructions. */
static __inline__ void cCoreSaveItem_setPos(cCoreSaveItem *item, int k, float v)
{
    float f = v * 10.0f;

    FPU_CVT_W_S(f, f);
    FPU_MFC1(item->pos[k], f);
}

/* extra and flag: with plain member stores at the call, 2 words differ (the two address adds take
 * their operands the other way round); with one helper for both, 20 words differ. */
static __inline__ void cCoreSaveItem_setExtra(cCoreSaveItem *item, int extra)
{
    item->extra = extra;
}

static __inline__ void cCoreSaveItem_setFlag(cCoreSaveItem *item, unsigned char flag)
{
    item->flag = flag;
}

/* Store the heading from an angle in radians: its degrees halved, so one step is 2 degrees. */
static __inline__ void cCoreSaveItem_setYaw(cCoreSaveItem *item, float rad)
{
    float f = rad * 57.2957764f * 0.5f;

    FPU_CVT_W_S(f, f);
    FPU_MFC1(item->yaw, f);
}

/* For the first used slot with serial `serial`: store the position, the yaw (from rot->y), extra
 * and *flag. Does nothing when D_00747A50[1] is 0, there is no record, or no used slot matches. */
__attribute__((section(".text.func_001FB1C0")))
void func_001FB1C0(cCoreSave *self, unsigned short serial, cVec *pos, cVec *rot,
                   int extra, unsigned char *flag)
{
    unsigned int i;

    if (D_00747A50[1] == 0) return;
    if (self->data == 0) return;
    for (i = 0; i < CORESAVE_ITEM_NUM; i++) {
        if (self->data->item[i].stage != 0xFFFF && self->data->item[i].serial == serial) {
            cCoreSaveItem_setPos(&self->data->item[i], 0, pos->x);
            cCoreSaveItem_setPos(&self->data->item[i], 1, pos->y);
            cCoreSaveItem_setPos(&self->data->item[i], 2, pos->z);
            cCoreSaveItem_setYaw(&self->data->item[i], rot->y);
            /* steering: without the block 10 words differ (i and the record offset trade
             * registers); around the setFlag call alone, 4 words differ. */
            do {
                cCoreSaveItem_setExtra(&self->data->item[i], extra);
                cCoreSaveItem_setFlag(&self->data->item[i], *flag);
            } while (0);
            return;
        }
    }
}
