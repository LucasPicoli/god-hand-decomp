/* sn-2.95.3-136 matched TU. */

#include "godhand/cSnd.h"
#include "godhand/cBgmData.h"
#include "godhand/globals.h"

extern cBgmData *cSnd_GetBgmData(cSnd *, int);
extern cBgmHead *cBgmData_GetHeadPtr(cBgmData *);
extern cBgmTbl *cBgmData_GetTblPtr(cBgmData *, int);
extern void cBgmData_Reset(cBgmData *);

/* Fire cSndBgmNode_SetFlagsFade on every live node with CSND_BGM_FLAG_ALL_PAUSED set. */
__attribute__((section(".text.cSnd_BgmFlaggedNodeKick")))
void cSnd_BgmFlaggedNodeKick(cSnd *self, float arg)
{
    cSndBgmNode *node;
    for (node = self->bgmHead; node != 0; node = node->next) {
        if (node->state2 != CSND_BGM_NODE_FINISHED
            && (node->flags & CSND_BGM_FLAG_ALL_PAUSED) != 0)
            cSndBgmNode_SetFlagsFade(node, CSND_BGM_FLAG_ALL_PAUSED_BACK, CSND_BGM_FLAG_ALL_PAUSED,
                                     arg);
    }
}

/* fields cSnd.h does not name yet; see cSnd_fields.h */
#define CSND_HIT(s) (*(cBgmHit **)((char *)(s) + 0x24))













/* Scale of the hit table, or the default when it is missing or not v1.3. */
__attribute__((section(".text.cSnd_GetBgmHitScale")))
float cSnd_GetBgmHitScale(cSnd *self)
{
    if (CSND_HIT(self) != 0 && func_003A5678(CSND_HIT(self), D_0044D100) == 0 && CSND_HIT(self)->version == 1.3f)
        return CSND_HIT(self)->scale;
    return 0.018f;
}

/* Claim the first unused bgm node slot out of 16 and return it, or 0. */
__attribute__((section(".text.cSnd_AllocBgmNode")))
cSndBgmNode *cSnd_AllocBgmNode(cSnd *self)
{
    int i;
    for (i = 0; i < 0x10; i++) {
        if (cSndBgmNode_IsActive(func_002D2DB0(self, i)) == 0) {
            /* (cSndBgmNode *): func_002D2DB0 returns the address as an int */
            cSndBgmNode_Init((cSndBgmNode *)func_002D2DB0(self, i));
            /* (cSndBgmNode *): func_002D2DB0 returns the address as an int */
            return (cSndBgmNode *)func_002D2DB0(self, i);
        }
    }
    return 0;
}
