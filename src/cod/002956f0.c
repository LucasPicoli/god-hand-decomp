/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cScenario.h"
#include "godhand/cEmSetParam.h"
#include "godhand/fpu.h"

/* Two setters, our guess: retail reads the whole halfword and word (0x295778, 0x295784). With the
 * fields set in place, 2 words differ (of 92). */
static __inline__ void cRoomSaveEm_setObj(cRoomSaveEm *slot, int id)
{
    slot->objNo = id - EMSET_OBJ_BASE;
}

static __inline__ void cRoomSaveEm_setBank(cRoomSaveEm *slot, int bank)
{
    slot->seBank = bank - EMSET_OBJ_BASE;
}

/* Keep a live 0x220 or 0x223 enemy in a free saved record: actor id, enemy number, room flags,
 * sound, position, heading and vital, with appearance pattern 0x1E. Nothing while the extra game
 * runs, or when both records are in use. */
__attribute__((section(".text.func_002956F0")))
void func_002956F0(cEmSetParam *self, cEmActor *actor)
{
    /* cast: cEm00's view of the same enemy has the room record and cGameObj's fields */
    cEm00 *em = (cEm00 *)actor;
    cRoomSaveEm *slot;
    SET_EM_DATA *data;
    cGameObjVt *vt;
    cVec *v;

    if (D_003C2F84->extraGame == 1 || em == 0) {
        return;
    }
    /* (cGameObj *): cEm00 starts with cGameObj's fields. & 0xFF: retail masks the result
     * (0x29573C); without it, 91 for 92 instructions */
    if (!(cGameObj_idInRange((cGameObj *)em, 0x200, 0x300) & 0xFF)) {
        return;
    }
    if (em->hp <= 0) {
        return;
    }
    if (em->actorId != 0x220 && em->actorId != 0x223) {
        return;
    }
    slot = func_00295660(self);
    if (slot == 0) {
        return;
    }
    data = &em->setData;
    cRoomSaveEm_setObj(slot, em->actorId);
    cRoomSaveEm_setBank(slot, em->emNo);
    slot->flags = data->flags;
    slot->seNo = data->seNo;
    slot->appPattern = 0x1E;
    /* (cGameObj *): as above */
    vt = cGameObj_vt((cGameObj *)em);
    /* (char *): a delta is in bytes */
    v = vt->getPos((char *)em + vt->getPosDelta);
    {
        float t;

        /* The macros, as in cEmSetParam_updateSetDataPos: retail converts in t's own register
         * (cvt.w.s $f0, $f0 at 0x2957C8), where a C cast takes a second one, as rot's does
         * (0x295828). With casts, 91 for 92 instructions. */
        t = v->x * EMSET_POS_PER_UNIT;
        FPU_CVT_W_S(t, t);
        FPU_MFC1(slot->pos[0], t);
        t = v->y * EMSET_POS_PER_UNIT;
        FPU_CVT_W_S(t, t);
        FPU_MFC1(slot->pos[1], t);
        t = v->z * EMSET_POS_PER_UNIT;
        FPU_CVT_W_S(t, t);
        FPU_MFC1(slot->pos[2], t);
    }
    vt = cGameObj_vt((cGameObj *)em);
    /* (char *): the object to call on is a byte offset away */
    v = vt->getRot((char *)em + vt->getRotDelta);
    slot->rot = v->y * EMSET_ROT_PER_RAD;
    {
        int vital = em->hp;

        if (vital > 0) {
            slot->vital = vital;
        } else {
            slot->vital = 0;
        }
    }
    slot->entryNo = 0xFF;
}
