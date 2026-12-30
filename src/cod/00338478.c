/* cygnus-2.96: once every channel's stream holds a full block, drain one block from each channel and
 * restart its transfer. */
#include "godhand/criDtr.h"
#include "godhand/criSj.h"
#include "godhand/ps2rna.h"
__attribute__((section(".text.PS2RNA_ExecHndl")))
void PS2RNA_ExecHndl(RnaObj *o)
{
    SjChunk ck;
    int cnt;
    int i;
    SjObj *sj;

    if (o->unk58 != 1)
        return;
    cnt = 0;
    for (i = 0; i < o->nch; i++) {
        if (func_00340128(o->dtr[i]) != 1) {
            sj = o->ent[i]->obj;
            if (sj->vt->getNumData(sj, 0) == o->unk2C)
                cnt++;
        }
    }
    if (cnt != o->nch)
        return;
    for (i = 0; i < o->nch; i++) {
        sj = o->ent[i]->obj;
        sj->vt->getChunk(sj, 0, 0x7FFFFFFF, &ck);
        o->ent[i]->obj->vt->putChunk(o->ent[i]->obj, 0, &ck);
        sj = o->ent[i]->obj;
        sj->vt->getChunk(sj, 0, 0x7FFFFFFF, &ck);
        if (ck.len != o->unk2C)
            for (;;)
                ;
        sj = o->ent[i]->obj;
        sj->vt->putChunk(sj, 0, &ck);
        o->discardsw = 0;
        DTR_Start(o->dtr[i]);
    }
}
