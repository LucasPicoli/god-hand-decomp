/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cVecType.h"
#include "godhand/gameWork.h"
#include "godhand/fpu.h"

/* Item accessors, as in 001fb1c0.c and 001fb330.c. Retail adds the record's offset to the data
 * pointer, in that order (0x1FB04C), so each member is set through a helper. With the two calls of
 * cCoreSaveItem_setStage written in place 2 words differ (of 116), with that of setSerial, setKind,
 * setExtra or setFlag 1. The helpers are our guess. */
static __inline__ unsigned short itemStage(const cCoreSaveItem *item) { return item->stage; }
static __inline__ unsigned short itemSerial(const cCoreSaveItem *item) { return item->serial; }

static __inline__ void cCoreSaveItem_setSerial(cCoreSaveItem *item, int serial)
{
    item->serial = serial;
}

static __inline__ void cCoreSaveItem_setStage(cCoreSaveItem *item, int stage)
{
    item->stage = stage;
}

static __inline__ void cCoreSaveItem_setKind(cCoreSaveItem *item, int kind)
{
    item->kind = kind;
}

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

/* Remember an item for the current room in the first free slot and return its serial, the
 * record's item count before this one. With no slot free, the item with the lowest serial below
 * that count is freed (the first slot's, if none is) and the call is made again. Returns 0 when
 * there is no record or the room id's area byte is 0. */
__attribute__((section(".text.cCoreSave_addItem")))
unsigned short cCoreSave_addItem(cCoreSave *self, int kind, cVec *pos, cVec *rot, int extra,
                                 unsigned char *flag)
{
    unsigned int i, j;
    unsigned int oldest;
    unsigned short least;
    unsigned short serial;

    if (self->data == 0) return 0;
    if (gameWork_roomArea(&D_007474A0) == 0) return 0;
    for (i = 0; i < CORESAVE_ITEM_NUM; i++) {
        if (itemStage(&self->data->item[i]) == 0xFFFF) {
            serial = self->data->itemNum++;
            cCoreSaveItem_setSerial(&self->data->item[i], serial);
            cCoreSaveItem_setStage(&self->data->item[i], D_007474A0.room);
            cCoreSaveItem_setKind(&self->data->item[i], kind);
            cCoreSaveItem_setPos(&self->data->item[i], 0, pos->x);
            cCoreSaveItem_setPos(&self->data->item[i], 1, pos->y);
            cCoreSaveItem_setPos(&self->data->item[i], 2, pos->z);
            cCoreSaveItem_setYaw(&self->data->item[i], rot->y);
            cCoreSaveItem_setExtra(&self->data->item[i], extra);
            cCoreSaveItem_setFlag(&self->data->item[i], *flag);
            return serial;
        }
    }
    least = self->data->itemNum;
    oldest = 0;
    for (j = 0; j < CORESAVE_ITEM_NUM; j++) {
        if (itemSerial(&self->data->item[j]) < least) {
            least = itemSerial(&self->data->item[j]);
            oldest = j;
        }
    }
    cCoreSaveItem_setStage(&self->data->item[oldest], 0xFFFF);
    return cCoreSave_addItem(self, kind, pos, rot, extra, flag);
}
