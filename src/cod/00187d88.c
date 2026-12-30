/* sn-2.95.3-136 matched TU. */

#include "godhand/cOmBreakable.h"
#include "godhand/cDamageManage.h"
#include "godhand/cModelFn.h"

/* Set up a breakable with a 0.6 x 1.5 x 0.6 damage-take box and a radius 1 damage-give sphere, one hit point, and hide its first mesh while it is whole. */
__attribute__((section(".text.cOmBreakable_setupSmallBox")))
int cOmBreakable_setupSmallBox(cOmBreakable *em)
{
    cVec v[4];             /* size twice, offset, rotation */
    cVec *ofs;
    cVec *rot;
    cVec *size;
    float *ov;
    void *slot;
    void *give;
    int i, idx, lo, cnt1, cnt2;
    unsigned char ok1, ok2;
    cParts *pieceA;
    cParts *pieceB;

    func_001B6FB8(&em->base);
    size = &v[1];
    ofs = &v[2];
    v[0].x = 0.6f;
    v[0].y = 1.5f;
    v[0].z = 0.6f;
    v[1].y = 1.5f;
    v[0].w = 1.0f;
    v[1].x = 0.6f;
    v[1].z = 0.6f;
    size->w = 1.0f;
    v[2].x = 0.0f;
    v[2].y = 0.0f;
    v[2].z = 0.0f;
    ofs->w = 1.0f;
    slot = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)em, 2);
    em->dmgTake = slot;
    if (slot != 0) {
        rot = &v[3];
        v[3].x = 0.0f;
        v[3].y = 0.0f;
        v[3].z = 0.0f;
        rot->w = 1.0f;
        func_001FD9D8(slot, (const struct cMatrix *)em->base.mtx, ofs, rot, size);
    }
    give = cDamageManage_CreateDamageGive(&D_00574380, 0, (cGameObj *)em);
    em->dmgGive = give;
    if (give != 0) {
        ov = &v[3].x;
        v[3].x = 0.0f;
        v[3].y = 0.0f;
        v[3].z = 0.0f;
        ov[3] = 1.0f;
        cDamageUnit_AddDamageCollSphere(give, (const struct cMatrix *)em->base.mtx, (const cVec *)ov, 1.0f);
        *(short *)(((char *)em->dmgGive) + 0x46) = 0x2E;
        *(int *)(((char *)em->dmgGive) + 0x4C) = 0;
        cDamageUnit_SetDamageCollActive(em->dmgGive, 0);
    }
    em->base.hp = em->base.hpMax = 1;
    em->wait = 30;
    /* (cModel *): cOmBreakable starts with cModel's fields */
    cModel_getMeshPtr((cModel *)em, 0)->dispFlags |= COMBREAK_MESH_HIDE;
    cModel_getMeshPtr((cModel *)em, 1)->dispFlags &= ~COMBREAK_MESH_HIDE;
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
            if (!(i < COMBREAK_PIECE_END && em->base.partNum != i)) break;
        }
    }
    return 1;
}
