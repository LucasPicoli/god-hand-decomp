/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmSetParam.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cDataManager.h"
#include "godhand/cEmSetParam.h"
#include "godhand/cOmEntry.h"
#include "godhand/cVec.h"
#include "godhand/heapArena.h"
#include "godhand/player.h"

/* The room save, the stage's collision set and the enemy manager. The helpers are our guess: each
 * address is formed in a register of its own and then put in $a0 (0x1C3D34, 0x1C3D4C, 0x1C3D0C and
 * 0x1C3E24). With the three objects named in the calls, 157 for 159 instructions. */
static __inline__ cRoomSave *roomSave(void)
{
    return &D_005E8658;
}

static __inline__ cCollisionScroll *collScroll(void)
{
    return &D_005CAE50;
}

static __inline__ cEmManage *emManage(void)
{
    return &D_005864F0;
}

/* Creates an object for every entry of the room file's placement block hdr: returns 0 when the
 * reader doesn't take the block, else 1. From OMSET_VER_KEYED on, an entry whose one-shot slot is
 * used creates nothing, and the collision layer it names is turned off instead. Each object is
 * given its entry, position and rotation through its methods; an item is first fixed in place. For
 * an OMSET_KIND_STANDIN entry the data and sounds of a stand-in enemy are loaded, when there is
 * one. A block of version 1 or later also gives the object its life, when the entry has one, and a
 * keyed one its two names and the entry's owner byte. */
__attribute__((section(".text.cOmSetParam_setOmData")))
int cOmSetParam_setOmData(cOmSetParam *self, SmoHeader *hdr)
{
    SET_EM_DATA data;
    unsigned short i;

    if (SmoReader_bind(&self->reader, hdr) == 0) {
        return 0;
    }
    for (i = 0; i < self->reader.hdr->count; i++) {
        long key = 0;
        /* (cOmSetEntry *): the reader takes any SMO body as words */
        cOmSetEntry *entry = (cOmSetEntry *)self->reader.body + i;
        cOmBase *obj;
        int size;

        if (self->reader.hdr->version >= OMSET_VER_KEYED) {
            key = entry->key0;
            if (func_002BED08(roomSave(), key) == 1) {
                cCollisionScroll_SetCollEnableByName(collScroll(), entry->key1, 0);
                continue;
            }
            size = (entry->flags & OMSET_F_BIG) ? OMSET_SIZE_BIG : OMSET_SIZE_SMALL;
        } else {
            size = OMSET_SIZE_SMALL;
        }
        /* (cOmBase *): every placed object is one */
        obj = (cOmBase *)CreateObj(entry->objNo | size, 0xFFFF);
        if (obj == 0) {
            continue;
        }
        if (func_001B8030((cGameObj *)obj) == 1) {
            obj->flags0 |= COMBASE_F0_PLACED;
            cOmItem_setFixPos((cOmEntry *)obj, &entry->pos);
        }
        CVCALL_FN(obj, 19, cOmBaseSetEntryFn)(CVCALL_THIS(obj, 19), entry);
        CVCALL_FN(obj, 14, cOmBaseVecFn)(CVCALL_THIS(obj, 14), &entry->pos);
        CVCALL_FN(obj, 15, cOmBaseVecFn)(CVCALL_THIS(obj, 15), &entry->rot);
        if (entry->kind == OMSET_KIND_STANDIN) {
            CVEC_ZERO(data.pos);
            data.entryNo = EM_ENTRY_NONE;
            if (cEmManage_pickStandInEm(emManage(), &data) != 0xFFFF) {
                if (cDataManager_isLoaded(&D_005864E0, data.objId) == 0) {
                    cDataManager_loadWait(&D_005864E0, data.objId, &D_00754220, 1);
                }
                cDataManager_loadSeWait(&D_005864E0, data.objId, data.seBank, data.seNo);
            }
        }
        if (self->reader.hdr->version != 0) {
            if (entry->life > OMSET_MIN_LIFE) {
                obj->life = entry->life;
            }
            if (self->reader.hdr->version >= OMSET_VER_KEYED) {
                obj->name = key;
                obj->modelHandle = entry->key1;
                obj->unk2FD = entry->owner;
            }
        }
    }
    return 1;
}
