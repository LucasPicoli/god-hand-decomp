/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cVecType.h"
#include "godhand/gameWork.h"
#include "godhand/fpu.h"

/* Store coordinate k of item's position from v, in tenths of a unit. */
static __inline__ void cCoreSaveItem_setPos(cCoreSaveItem *item, int k, float v)
{
    float f = v * 10.0f;
    int n;

    FPU_TO_INT(n, f);
    item->pos[k] = n;
}

/* Store the heading from an angle in radians: its degrees halved, so one step is 2 degrees. */
static __inline__ void cCoreSaveItem_setYaw(cCoreSaveItem *item, float rad)
{
    float f = rad * 57.2957764f * 0.5f;
    int n;

    FPU_TO_INT(n, f);
    item->yaw = n;
}

static __inline__ void cCoreSaveItem_setExtra(cCoreSaveItem *item, int extra)
{
    item->extra = extra;
}

static __inline__ void cCoreSaveItem_setFlag(cCoreSaveItem *item, unsigned char flag)
{
    item->flag = flag;
}

/* For the first used slot with serial `serial`: store the position, the yaw (from rot->y), extra
 * and *flag. Does nothing when the room id's area byte is 0, there is no record, or no used slot
 * matches. */
__attribute__((section(".text.func_001FB1C0")))
void func_001FB1C0(cCoreSave *self, unsigned short serial, cVec *pos, cVec *rot,
                   int extra, unsigned char *flag)
{
    unsigned int i;

    if (ROOM_AREA(D_007474A0.room) == 0) return;
    if (self->data == 0) return;
    for (i = 0; i < CORESAVE_ITEM_NUM; i++) {
        if (self->data->item[i].stage != 0xFFFF && self->data->item[i].serial == serial) {
            cCoreSaveItem_setPos(&self->data->item[i], 0, pos->x);
            cCoreSaveItem_setPos(&self->data->item[i], 1, pos->y);
            cCoreSaveItem_setPos(&self->data->item[i], 2, pos->z);
            cCoreSaveItem_setYaw(&self->data->item[i], rot->y);
            cCoreSaveItem_setExtra(&self->data->item[i], extra);
            cCoreSaveItem_setFlag(&self->data->item[i], *flag);
            return;
        }
    }
}
