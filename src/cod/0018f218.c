/* sn-2.95.3-136 matched TU. */

#include "godhand/cOmDamageBox.h"
#include "godhand/player.h"
#include "godhand/pl00.h"
#include "godhand/cDamageManage.h"

/* Set up a 0.872 x 1.34 damage-take cylinder and a radius 2.5 damage-give sphere sized by the player's power, 50 hit points, and flag every piece. */
__attribute__((section(".text.cOmDamageBox_setupGuard")))
int cOmDamageBox_setupGuard(cOmDamageBox *em)
{
    cVec v[4];             /* size twice, offset, rotation */
    cVec *ofs;
    cVec *rot;
    float *ov;
    void *slot;
    void *give;
    pl00 *pl;
    int i, idx, lo, cnt1, cnt2;
    unsigned char ok1, ok2;
    cParts *pieceA;
    cParts *pieceB;

    func_001B6FB8(&em->base);
    ofs = &v[2];
    v[0].x = 0.872f;
    v[0].y = 1.34f;
    v[0].z = 0.872f;
    v[1].y = 1.34f;
    v[0].w = 1.0f;
    v[1].x = 0.872f;
    v[1].z = 0.872f;
    v[1].w = 1.0f;
    v[2].x = 0.0f;
    v[2].y = 0.0f;
    v[2].z = 0.0f;
    ofs->w = 1.0f;
    give = cDamageManage_CreateDamageGive(&D_00574380, 3, (cGameObj *)em);
    em->dmgGive = give;
    if (give != 0) {
        /* (pl00 *): Getplayer returns a cGameObj *, and the player is a pl00 */
        pl = (pl00 *)Getplayer();
        ov = &v[3].x;
        v[3].x = 0.0f;
        v[3].y = 0.0f;
        v[3].z = 0.0f;
        ov[3] = 1.0f;
        cDamageUnit_AddDamageCollSphere(em->dmgGive, (const struct cMatrix *)em->base.mtx, (const cVec *)ov, 2.5f);
        *(short *)(((char *)em->dmgGive) + 0x46) = 0x52;
        *(int *)(((char *)em->dmgGive) + 0x4C) = (int)(pl->power * 80.0f);
        cDamageUnit_SetDamageCollActive(em->dmgGive, 0);
    }
    slot = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)em, 2);
    em->dmgTake = slot;
    if (slot != 0) {
        rot = &v[3];
        v[3].x = 0.0f;
        v[3].y = 0.0f;
        v[3].z = 0.0f;
        rot->w = 1.0f;
        cDamageUnit_AddDamageCollCylinder(slot, (const struct cMatrix *)em->base.mtx, (const cVec *)&ofs->x, (const cVec *)&rot->x, v[1].y, v[1].x * 0.5f);
    }
    em->unk65C = 0;
    em->base.hp = em->base.hpMax = 50;
    cOmBase_setMeshDispFromLayer(em, 0, 1);
    cOmBase_setMeshDispFromLayer(em, 0x40, 0);
    i = COMBREAK_PIECE_FIRST;
    if (em->base.partNum != i) {
        lo = 0;
        idx = 1;
        while (1) {
            /* cOmBase_childAt written out twice: its count store into v[1] is a dead store
             * retail keeps.
             * (cParts *): children is typed cOmBase **, its entries are parts (0x14C0E0) */
            ok1 = ((*(int *)&v[1] = cnt1 = em->base.partNum), (idx >= lo && i < cnt1));
            if (ok1) pieceA = (cParts *)em->base.children[i]; else pieceA = 0;
            pieceA->partFlags |= COMBREAK_PART_NO_LOCAL;
            ok2 = ((*(int *)&v[1] = cnt2 = em->base.partNum), (idx >= lo && i < cnt2));
            if (ok2) pieceB = (cParts *)em->base.children[i]; else pieceB = 0;
            pieceB->partFlags |= COMBREAK_PART_NO_PARENT;
            i++;
            idx++;
            if (!(i < 7 && em->base.partNum != i)) break;
        }
    }
    return 1;
}
