/* sn-2.95.3-136 matched TU. */

#include "godhand/cSnd.h"
#include "godhand/cBgmData.h"

extern cBgmData *cSnd_GetBgmData(cSnd *, int);
extern cBgmHead *cBgmData_GetHeadPtr(cBgmData *);
extern cBgmTbl *cBgmData_GetTblPtr(cBgmData *, int);
extern void cBgmData_Reset(cBgmData *);

__attribute__((section(".text.cSnd_SeCheckParam")))
int cSnd_SeCheckParam(void *self, short bank, short no, struct SndSeParam *out)
{
    if (SdeIssTblGet(bank, no, out) == -1)
        return -1;
    return 0;
}

/* Fade the nodes of one bgm request (or all when reqNo is -1). */
__attribute__((section(".text.cSnd_BgmEvFadeSet")))
void cSnd_BgmEvFadeSet(cSnd *self, int bgmPt, int reqNo, float time, float level, float weight)
{
    cSndBgmNode *node;
    for (node = self->bgmHead; node != 0; node = node->next) {
        if (reqNo == -1 || ((node->bank - 0x80) == bgmPt && node->reqNo == reqNo)) {
            if (0.0f <= weight) {
                float w = GetSequenceBlendWeight_373938(node, 0);
                UpdateSequenceNodeWeighted_373560(node, -1, w * weight);
            }
            cSndBgmNode_FadeTo(node, time, level);
        }
    }
}

/* Fade out every node of bgm part bgmPt except those of request keepReq. */
__attribute__((section(".text.cSnd_BgmFadeOutAll")))
void cSnd_BgmFadeOutAll(cSnd *self, int bgmPt, int keepReq, float time)
{
    cSndBgmNode *node;
    for (node = self->bgmHead; node != 0; node = node->next) {
        if ((node->bank - 0x80) == bgmPt && node->reqNo != keepReq) {
            if (func_00373A58(node) == 1)
                cSndBgmNode_FadeOut(node, 3.0f);
            else
                cSndBgmNode_FadeOut(node, time);
        }
    }
}

__attribute__((section(".text.cSnd_BgmEvIsReady")))
int cSnd_BgmEvIsReady(cSnd *self, int bgmPt, int reqNo)
{
    cSndBgmNode *node = cSnd_FindBgmNode(self, bgmPt, reqNo);
    if (node != 0 && cSndBgmNode_IsDone(node) == 0)
        return 0;
    return 1;
}
