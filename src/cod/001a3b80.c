/* sn-2.95.3-136: enemy setup with a damage-take volume, then the enemy work defaults (0x19DD30);
 * volume build as SpawnDamageTakeVolumeE. */
#include "godhand/cOmHitVolumeSetup.h"

__attribute__((section(".text.func_001A3B80")))
int func_001A3B80(cOmHitVolume *em)
{
    cVec v[4];             /* size twice, offset, rotation */
    cVec *ofs;
    cVec *rot;
    cVec *size;
    void *slot;

    func_001B6FB8(&em->base);
    size = &v[1];
    ofs = &v[2];
    v[0].x = 1.2f;
    v[0].y = 4.25f;
    v[0].z = 1.2f;
    v[1].y = 4.25f;
    v[0].w = 1.0f;
    v[1].x = 1.2f;
    v[1].z = 1.2f;
    size->w = 1.0f;
    v[2].x = 0.0f;
    v[2].y = 0.0f;
    v[2].z = 0.0f;
    ofs->w = 1.0f;
    slot = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)em, 2);
    em->damageTake = slot;
    if (slot != 0) {
        rot = &v[3];
        v[3].x = 0.0f;
        v[3].y = 0.0f;
        v[3].z = 0.0f;
        rot->w = 1.0f;
        func_001FD9D8(slot, (const struct cMatrix *)((char *)em + 0x80), ofs, rot, size);
    }
    em->base.hpMax = 1;
    em->base.hp = 1;
    em->table = em->tableData;
    em->count = 20;
    em->unk5EC = 7;
    em->unk5E8 = 0;
    em->unk5E4 = 0;
    em->unk5F0 = 0;
    em->unk5F6 = 0;
    em->unk5F4 = -1;
    func_001C28A0(em);
    return 1;
}
