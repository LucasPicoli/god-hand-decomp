/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"

/* Runs one BGM node whose track weights follow the row of shorts func_002D05B8 gives for saveWt.
 * State 0 starts the node once saveWt isn't 0, its param is in the BGM attributes and no 0x1FF00
 * flag is set; with flags bit 1 the weights start at the row (and the bit is cleared), else at 0.
 * State 1 moves each weight toward its target by step, retargets when saveWt changes (fading out
 * at 0) and fades out when the param leaves the attributes. State 2: once func_00373A58 returns 1
 * and wait has run out, clears flag 8 and goes back to state 0; otherwise, while the param is in
 * the attributes and saveWt isn't 0, fades the node in again. */
__attribute__((section(".text.func_002CCD80")))
void func_002CCD80(cSndBgmNode *node)
{
    int switched = func_002CCB58(node);
    short *tbl = func_002D05B8(&D_005FEE00,
        node->entry->unk08 + node->entry->unk00 * node->saveWt);
    float time;
    int i;

    switch (node->state2) {
    case 0:
        if (node->saveWt == 0)
            return;
        if ((cSnd_GetBgmAttr(&D_005FEE00) & node->param) == 0)
            return;
        if (node->flags & 0x1FF00)
            return;
        if (cSndBgmNode_Start(node) == 0)
            return;
        SetSequenceFlags_373810(node, 8);
        if (node->flags & 2) {
            for (i = 0; i < func_00373B30(node); i++)
                func_003738A0(node, i, tbl[i]);
            node->flags &= ~2;
            time = node->unk34;
        } else {
            for (i = 0; i < func_00373B30(node); i++)
                func_003738A0(node, i, 0.0f);
            if (switched == 1)
                time = D_005FEE00.unk124;
            else if (node->prevWt == 0)
                time = node->entry->unk0C;
            else
                time = 60.0f;
        }
        for (i = 0; i < func_00373B30(node); i++) {
            node->target[i] = tbl[i];
            node->step[i] = (node->target[i] - GetSequenceBlendWeight_373938(node, i)) / time;
        }
        node->state2 = 1;
        node->matchWt = node->saveWt;
        /* fall through */
    case 1:
        if (node->saveWt != node->matchWt) {
            if (switched == 1)
                time = D_005FEE00.unk124;
            else
                time = node->entry->unk0C;
            for (i = 0; i < func_00373B30(node); i++) {
                node->target[i] = tbl[i];
                node->step[i] = (node->target[i] - GetSequenceBlendWeight_373938(node, i)) / time;
            }
            if (node->saveWt == 0) {
                cSndBgmNode_FadeOut(node, time);
                node->state2 = 2;
            }
            node->matchWt = node->saveWt;
        }
        for (i = 0; i < func_00373B30(node); i++) {
            if (GetSequenceBlendWeight_373938(node, i) != node->target[i]) {
                if (__builtin_fabsf(node->target[i] - GetSequenceBlendWeight_373938(node, i))
                    < __builtin_fabsf(node->step[i]))
                    func_003738A0(node, i, node->target[i]);
                else
                    func_003738A0(node, i, GetSequenceBlendWeight_373938(node, i) + node->step[i]);
            }
        }
        if ((cSnd_GetBgmAttr(&D_005FEE00) & node->param) == 0) {
            cSndBgmNode_FadeOut(node, 0.0f);
            node->wait = 0x3C;
            node->state2 = 2;
        }
        break;
    case 2:
        if (func_00373A58(node) == 1) {
            if (node->wait == 0) {
                ClearFlagBits_373858(node, 8);
                node->state2 = 0;
                return;
            }
            node->wait--;
        }
        if ((cSnd_GetBgmAttr(&D_005FEE00) & node->param) == 0)
            return;
        if (node->saveWt == 0)
            return;
        cSndBgmNode_FadeIn(node, 60.0f);
        node->matchWt = -1;
        node->state2 = 1;
        node->wait = 0;
        return;
    }
}
