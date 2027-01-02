/* sn-2.95.3-136 matched TU. */
/* C++ for cVecCtor: the position is built at 0x50 of the stack and copied to 0x40 by the copy
 * constructor (0x295224 to 0x29523C). In C, with a helper that does the same for the address it is
 * given, 7 words differ (of 71). */
#include "godhand/cVecCtor.h"

extern "C" {
#include "godhand/cEmSetParam.h"
#include "godhand/fpu.h"

/* Where entry places its enemy. The helper is our guess: with the vector and its copy in
 * func_002951B0 itself, 8 words differ (of 71). */
static __inline__ cVecCtor storedPos(const cRoomSaveEm *entry)
{
    cVecCtor v(storedLen(entry->pos[0]), storedLen(entry->pos[1]), storedLen(entry->pos[2]));

    return v;
}

/* Creates the enemy that entry places: hands its record, with the position, the heading and the
 * actor and sound bank numbers converted, to the enemy manager. Returns the new enemy, or 0. self
 * is not read. */
__attribute__((section(".text.func_002951B0")))
cEmActor *func_002951B0(cEmSetParam *self, cRoomSaveEm *entry)
{
    SET_EM_DATA data;

    CVEC_ZERO(data.pos);
    data.entryNo = EM_ENTRY_NONE;
    data.objId = entry->objNo + EMSET_OBJ_BASE;

    cVecCtor pos = storedPos(entry);

    cVec_copy3(&data.pos, &pos);
    data.rot = entry->rot * EMSET_ROT_SCALE;
    data.seBank = entry->seBank + EMSET_OBJ_BASE;
    data.flags = entry->flags;
    data.seNo = entry->seNo;
    data.appPattern = entry->appPattern;
    data.entryNo = entry->entryNo;
    return cEmManage_EntryEm(&D_005864F0, &data, 0, 0);
}
}
