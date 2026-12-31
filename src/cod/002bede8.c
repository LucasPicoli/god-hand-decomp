/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmSetParam.h"
#include "godhand/cRoomSave.h"
#include "godhand/fpu.h"
#include "godhand/newlibString.h"

/* Packs one placement of the room file into a room-save record; dead and vital are left as they
 * are. A function of the record is our guess: with its body written out and em set to
 * &self->data->em[i], 71 for 72 instructions (0x2BEE58, 0x2BEE5C). */
static __inline__ void cRoomSaveEm_setFromSrc(cRoomSaveEm *em, const cRoomSaveSrc *src)
{
    float t;

    /* FPU_TO_INT converts in place, as retail (cvt.w.s $f0, $f0 at 0x2BEE64); with (int),
     * 20 words differ (of 72). */
    t = src->pos[0] * EMSET_POS_PER_UNIT;
    FPU_TO_INT(em->pos[0], t);
    t = src->pos[1] * EMSET_POS_PER_UNIT;
    FPU_TO_INT(em->pos[1], t);
    t = src->pos[2] * EMSET_POS_PER_UNIT;
    FPU_TO_INT(em->pos[2], t);
    em->rot = src->rot * EMSET_ROT_PER_RAD;
    em->flags = src->flags;
    em->seNo = src->seNo;
    em->appPattern = src->appPattern;
    em->seBank = src->seBank;
    em->objNo = src->objNo;
    em->entryNo = src->id;
}

/* Clears the current page's enemy records, stores num as their count and fills the first num
 * records from src. num is not checked against ROOMSAVE_EM_NUM. */
__attribute__((section(".text.func_002BEDE8")))
void func_002BEDE8(cRoomSave *self, unsigned int num, const cRoomSaveSrc *src)
{
    unsigned int i;

    func_003A52F0(self->data->em, 0, sizeof(self->data->em));
    func_002BEDC8(self, num);
    for (i = 0; i < num; i++) {
        cRoomSaveEm_setFromSrc(&self->data->em[i], &src[i]);
    }
}
