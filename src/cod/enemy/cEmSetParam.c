/* TU: cEmSetParam [enemy] - recovered C++ class. */
#include "godhand/cEmSetParam.h"
#include "godhand/cDataManager.h"
#include "godhand/cGameObj.h"
#include "godhand/cVec.h"
#include "godhand/heapArena.h"
#include "godhand/vecInline.h"

/* True when the record's enemy is still to be created. Retail has the flag of this test and no
 * compare with 1 (xori 0x294D10, 0x294E00); the helper is our guess: with the tests written in
 * place, 6 words differ (of 180). */
static __inline__ int emLeft(const cRoomSaveEm *em)
{
    return em->dead != EMSET_ENTRY_DONE;
}

/* Creates the enemies the room save still has. Returns at once, with stopFlag cleared, when it is
 * EMSET_STOP. First loads each record's actor data, if it isn't loaded, and its sounds; if that
 * was for an id below 0x2A0 other than 0x23B, or UpdateSlotCurValues_295860 created an enemy from
 * self's own two records, func_00294F70 loads its actor and sounds. Then hands each record without
 * EMSET_ENTRY_HELD to the enemy manager, and gives the new enemy the record's health when it has
 * one. */
__attribute__((section(".text.cEmSetParam_setEmAll")))
void cEmSetParam_setEmAll(cEmSetParam *self)
{
    SET_EM_DATA data;
    unsigned int i;
    int num;

    if (self->stopFlag == EMSET_STOP) {
        self->stopFlag = 0;
        return;
    }
    CVEC_ZERO(data.pos);
    data.entryNo = 0xFF;
    num = 0;
    for (i = 0; i < func_002BEDD8(&D_005E8658); i++) {
        cRoomSaveEm *em = cRoomSave_getEm(&D_005E8658, i);

        if (emLeft(em)) {
            int id;

            if (cDataManager_isLoaded(&D_005864E0, em->objNo | EMSET_OBJ_BASE) == 0) {
                cDataManager_loadWait(&D_005864E0, em->objNo | EMSET_OBJ_BASE, &D_00754220, 1);
            }
            cDataManager_loadSeWait(&D_005864E0, em->objNo | EMSET_OBJ_BASE,
                                    em->seBank | EMSET_OBJ_BASE, em->seNo);
            id = em->objNo + EMSET_OBJ_BASE;
            if (id < 0x2A0 && id != 0x23B) {
                num++;
            }
        }
    }
    /* (char *): both take self as bytes */
    if (UpdateSlotCurValues_295860((char *)self) == 1 || num != 0) {
        func_00294F70((char *)self);
    }
    for (i = 0; i < func_002BEDD8(&D_005E8658); i++) {
        cRoomSaveEm *em = cRoomSave_getEm(&D_005E8658, i);
        cEmActor *actor;

        if (!emLeft(em) || (em->flags & EMSET_ENTRY_HELD)) {
            continue;
        }
        data.objId = em->objNo + EMSET_OBJ_BASE;
        {
            cVec pos;
            cVec tmp;

            /* built in tmp and copied to pos (0x294E68 to 0x294E7C): straight from tmp, 178
             * instructions for 180 */
            vec4_set_point(&tmp.x, storedLen(em->pos[0]), storedLen(em->pos[1]),
                           storedLen(em->pos[2]));
            CVEC_COPY(pos, &tmp);
            cVec_copy3(&data.pos, &pos);
        }
        data.rot = em->rot * EMSET_ROT_SCALE;
        data.seBank = em->seBank + EMSET_OBJ_BASE;
        data.flags = em->flags;
        data.seNo = em->seNo;
        data.appPattern = em->appPattern;
        data.entryNo = em->entryNo;
        actor = cEmManage_EntryEm(&D_005864F0, &data, 0, 0);
        if (actor != 0 && em->vital > 0) {
            /* (cGameObj *): an enemy is a cGameObj */
            cGameObj_setHpClamped((cGameObj *)actor, em->vital);
        }
    }
}

/* Creates the enemy of entry no, unless the table is not loaded, the entry
 * is missing or done, or an enemy with its entry number is already listed.
 * Returns the new enemy, or 0. */
__attribute__((section(".text.cEmSetParam_setEm")))
cEmActor *cEmSetParam_setEm(cEmSetParam *self, unsigned char no)
{
    cRoomSaveEm *entry;

    if ((D_005E8658.data->flags & EMSET_LOADED) == 0)
        return 0;
    entry = cRoomSave_findEm(&D_005E8658, no);
    if (entry == 0)
        return 0;
    if ((entry->dead ^ EMSET_ENTRY_DONE) == 0)
        return 0;
    if (cEmManage_GetEm(&D_005864F0, entry->entryNo) != 0)
        return 0;
    if (entry->flags & EMSET_ENTRY_HELD)
        entry->flags &= ~EMSET_ENTRY_HELD;
    return func_002951B0(self, entry);
}

/* Stores the heading f (radians) in entry no, in room-file units. */
__attribute__((section(".text.cEmSetParam_updateSetDataRot")))
void cEmSetParam_updateSetDataRot(cEmSetParam *self, unsigned int no, float f) {
    cRoomSaveEm *entry = cRoomSave_findEm(&D_005E8658, no);
    if (entry != 0) {
        entry->rot = (short)(int)(f * EMSET_ROT_PER_RAD);
    }
}


/* Stores how the enemy of entry no appears. */
__attribute__((section(".text.cEmSetParam_updateSetDataAppPattern")))
void cEmSetParam_updateSetDataAppPattern(cEmSetParam *self, unsigned int no, unsigned char c) {
    cRoomSaveEm *entry = cRoomSave_findEm(&D_005E8658, no);
    c = c & 0xFF;
    if (entry != 0) {
        entry->appPattern = c;
    }
}
