/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cVecType.h"
#include "godhand/gameWork.h"
#include "godhand/fpu.h"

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
        if (cCoreSaveItem_stage(&self->data->item[i]) == 0xFFFF) {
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
        if (cCoreSaveItem_serial(&self->data->item[j]) < least) {
            least = cCoreSaveItem_serial(&self->data->item[j]);
            oldest = j;
        }
    }
    cCoreSaveItem_setStage(&self->data->item[oldest], 0xFFFF);
    return cCoreSave_addItem(self, kind, pos, rot, extra, flag);
}
