/* sn-2.95.3-136 matched TU. */
/* C++ for the game's cVec operators (cVec.h). */
extern "C" {

#include "godhand/espSys.h"
#include "godhand/espSpawn.h"
#include "godhand/espNodeFn.h"
#include "godhand/lensFlare.h"
#include "godhand/cNode.h"
#include "godhand/cCamManager.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/gsPacket.h"
#include "godhand/rand.h"
#include "godhand/globals.h"

#define ESP19_NODE_MAX 20

/* Spawn the nodes of the first 20 records of another effect. The first goes to the node's screen
 * position, the others along the line from it to (256, 224); a node whose start method fails is
 * released. Returns early, with a message, when that effect has no data or no EST magic, and after
 * the line is set up when D_003C3BB4 is below 0. */
__attribute__((section(".text.func_002F12B8")))
void func_002F12B8(Esp19Node *self)
{
    int *est;
    const estBody *body;
    espSpawn *rec;
    int num, i;
    cVec pos;
    cVec end;
    cVec first;
    cVec start;
    cVec dir;

    func_002FBED0(self);
    est = (int *)func_00306030(D_007419A0, self->dataKind, self->dataNo + 1); /* as words */
    if (est == 0) {
        func_002D9F68(self, D_0044EC08, self->dataKind, self->dataNo);
        return;
    }
    if (*est != EST_MAGIC) {
        func_002D9F68(self, D_0044EC28, self->dataKind, self->dataNo);
        return;
    }
    D_0061B670 = 1;
    est++; /* retail steps the pointer past the magic word (0x2F1360) */
    body = (const estBody *)est; /* what follows the magic */
    num = body->num;
    rec = (espSpawn *)(body + 1); /* the records */
    func_002B6310(&pos, &self->anim.base);
    cVec_set4(&end, 256.0f, 224.0f, 0.0f, 1.0f);
    CVEC_ZERO(first);
    cVec_set4(&start, 0.0f, 0.0f, 0.0f, 1.0f);
    sceVu0ApplyMatrix(&start, D_005CAFF0[0], &pos);
    sceVu0ScaleVectorXYZ(&start, &start, 1.0f / start.w);
    start.x += (float)(D_003C1180 / 2 - GS_WINDOW_CENTER); /* whole pixels */
    start.y += -1824.0f;
    D_0061B672 = (int)start.z; /* truncated */
    if (D_0061B672 <= 0xFFF0) {
        D_0061B672 += 5;
    }
    start.z = start.w;
    cVec_copy3(&D_0061B660, &start);
    {
        cVec tmp_;

        /* the difference is read back through tmp_'s address (0x2F1498); with CVEC_INIT_SUB 2
         * words differ (of 294) */
        CVEC_INIT_SUB_SPLIT_VIA_T(dir, tmp_, &end, &start);
    }
    if (D_003C3BB0 == 0) {
        D_003C3BB4 -= 0.05f;
    }
    if (D_003C3BB4 < 0.0f) {
        D_003C3BB4 = 0.0f;
        return;
    }
    if (num > ESP19_NODE_MAX) {
        num = ESP19_NODE_MAX;
    }
    for (i = 0; i < num; i++, rec++) {
        EspAnim *node = (EspAnim *)func_002FAB88(rec->espNo); /* the pool returns void * */
        if (node == 0) {
            continue;
        }
        {
            cVec nodePos;
            cEffectParam param;
            cVtEnt *vt;

            cEffectParam_init(&param);
            param.unk70 = 0;
            param.unk72 = 0;
            param.unk74 = 0;
            param.unk78 = 0;
            param.scale = *(cVec *)&self->anim.color; /* four floats, as a vector */
            param.scale.w = D_003C3BB4;
            self->anim.seed = irand();
            func_00300EF8(node, 0, rec, &param, self->anim.effNo, self->anim.killOwner, 0,
                          self->anim.killId, self->anim.effFlags, self->anim.effKind, 0,
                          self->anim.seed, 0);
            /* the node's start method, vtable entry 3 (0x2F1608 to 0x2F1618) */
            vt = (cVtEnt *)node->base.vt; /* cNode.vt is void * */
            /* char * for the entry's byte adjustment of this */
            if (((int (*)(void *, cEffectParam *))vt[3].pfn)((char *)node + vt[3].delta,
                                                            &param) == 0) {
                UpdateObjByIndexedOp_2FBE50(node);
                continue;
            }
            func_002B6310(&nodePos, &node->base);
            if (i == 0) {
                cVec_copy3(&first, &nodePos);
                cNode_setLocalTranslation(&node->base, &start);
            } else {
                float t = (nodePos.x - first.x) / (256.0f - first.x);
                cVec ret_;
                cVec prod;
                cVec tmp_;

                /* t's address is formed late; with CVEC_INIT_MUL_S_BOUND 292 for 294
                 * instructions */
                CVEC_INIT_MUL_S_LATE(prod, &dir, t);
                CVEC_ADD(&start, &prod);
                cVec_copy3(&nodePos, &ret_);
                cNode_setLocalTranslation(&node->base, &nodePos);
            }
            EspAnim_setLife(node, 1);
        }
    }
}

}
