/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cOmEntry.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"
#include "godhand/vu0.h"
#include "godhand/fpu.h"

/* The conversion is a volatile asm: in retail every conversion ends before the next load, pos after
 * each cvt.s.w (0x1FB408, 0x1FB410; again at 0x1FB434 and 0x1FB458) and DEG_TO_RAD at 0x1FB47C.
 * With (float) cc1 moves those loads up, 65 words differ (of 106). */
static __inline__ float fpu_fromInt(int n)
{
    float f;

    VU0_MTC1(f, n);
    FPU_CVT_S_W(f, f);
    return f;
}

#define DEG_TO_RAD  0.017453292f

/* Item getters: retail adds the record's offset first (0x1FB3E8). With one getter's member read at
 * the call instead: stage 103 words differ (of 106), pos 3; kind, serial, extra, flag or yaw 1
 * each. */
static __inline__ unsigned short itemStage(const cCoreSaveItem *item) { return item->stage; }
static __inline__ unsigned short itemKind(const cCoreSaveItem *item) { return item->kind; }
static __inline__ unsigned short itemSerial(const cCoreSaveItem *item) { return item->serial; }
static __inline__ unsigned short itemExtra(const cCoreSaveItem *item) { return item->extra; }
static __inline__ unsigned char itemFlag(const cCoreSaveItem *item) { return item->flag; }
static __inline__ float itemPos(const cCoreSaveItem *item, int k)
{
    return fpu_fromInt(item->pos[k]) * 0.1f;
}
static __inline__ float itemYaw(const cCoreSaveItem *item)
{
    return fpu_fromInt(item->yaw) * 2.0f * DEG_TO_RAD;
}

/* Spawn the saved items of the current room: each item record whose stage field equals the room id
 * gets an object with its kind, serial, drop item, position (tenths), heading (half degrees) and
 * flag byte. Does nothing when the room id's high byte (the area) is 0 or self->data is 0; an
 * item whose object isn't created is skipped. */
__attribute__((section(".text.cCoreSave_spawnItems")))
void cCoreSave_spawnItems(cCoreSave *self)
{
    unsigned int i;
    cOmEntry *obj;
    /* held: with D_007474A0.room at the test, 104 for 106 instructions (retail loads through the
     * pointer, 0x1FB348 and 0x1FB35C); with work->room in the loop as well, 104 */
    GameWork *work = &D_007474A0;

    if (ROOM_AREA(work->room) == 0)
        return;
    if (self->data == 0)
        return;
    for (i = 0; i < CORESAVE_ITEM_NUM; i++) {
        if (itemStage(&self->data->item[i]) != D_007474A0.room)
            continue;
        obj = (cOmEntry *)CreateObj(itemKind(&self->data->item[i]), 0xFFFF);
        if (obj == 0)
            continue;
        obj->entryId = itemSerial(&self->data->item[i]);
        /* (cGameObj *): upcast; (char *): the virtual call's delta is in bytes */
        cGameObj_vt((cGameObj *)obj)->initial(
            /* (char *), (cGameObj *): as above */
            (char *)obj + cGameObj_vt((cGameObj *)obj)->initialDelta);
        obj->base.dropItem = itemExtra(&self->data->item[i]);
        obj->base.pos->x = itemPos(&self->data->item[i], 0);
        obj->base.pos->y = itemPos(&self->data->item[i], 1);
        obj->base.pos->z = itemPos(&self->data->item[i], 2);
        obj->base.rot.y = itemYaw(&self->data->item[i]);
        obj->state = itemFlag(&self->data->item[i]);
    }
}
