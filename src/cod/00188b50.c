/* sn-2.95.3-136: func_00188B50, enemy setup with a 4.4 x 1.6 x 0.3 damage-take volume and the enemy work
 * defaults. */
#include "godhand/cOmHitVolumeSetup.h"

__attribute__((section(".text.func_00188B50")))
int func_00188B50(cOmHitVolume *em)
{
    cVec base; /* filled but never passed on; retail keeps its stores (0x188BB8-0x188BD0) */
    cVec size;
    cVec ofs;
    cVec rot;
    cVec *sz;
    cVec *of;
    cVec *rt;
    void *slot;

    func_001B6FB8(&em->base);
    base.x = 4.4f;
    base.y = 1.234f;
    base.z = 0.3f;
    base.w = 1.0f;
    sz = &size;
    size.x = 4.4f;
    sz->y = 1.6f; /* through sz: retail stores it through $s1 (0x188BD4) */
    size.z = 0.3f;
    sz->w = 1.0f; /* through sz: $s1 (0x188BDC) */
    of = &ofs;
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 0.0f;
    of->w = 1.0f; /* through of: $s2 (0x188BF0) */
    slot = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)em, 2);
    em->damageTake = slot;
    if (slot != 0) {
        rt = &rot;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        rt->w = 1.0f; /* through rt: $a3 (0x188C14) */
        func_001FD9D8(slot, (const struct cMatrix *)em->base.mtx, of, rt, sz);
    }
    cOmHitVolume_initWork(em, 1, em->tableData, 6, 0xC9, 0);
    func_001C28A0(em);
    return 1;
}
