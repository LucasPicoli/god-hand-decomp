/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/cEm00.h"      /* D_005CB010 */

/* room as two bytes: its high byte is the area (lbu 0x2D0F60) */
#define ROOM_AREA(room)  (((unsigned char *)&(room))[1])

/* Tests bits of a node's flags. A guess: retail doesn't show a helper, but in func_002D0EA0's first
 * loop only this form moves the mask out of the loop as retail does (0x2D0F34). */
static __inline__ int bgmFlag(const cSndBgmNode *n, int mask)
{
    return n->flags & mask;
}

/* Stage BGM control, called each frame: does nothing while the f138
 * countdown runs; then, when the stage asks for another request, fades the other nodes and after
 * f134 frames brings the new one back or starts it. Then, in a room other than 0, fades out some
 * requests (by D_005CB010, the enemies, bgmState and the room). Last, ducks or restores the current
 * request's level. */
__attribute__((section(".text.func_002D0EA0")))
void func_002D0EA0(cSnd *self)
{
    cSndBgmNode *node;
    int reqNo;

    self->f138--;
    if (self->f138 > 0)
        return;
    self->f138 = -1;
    reqNo = cSnd_GetStageBgmReq(self, D_007474A0.room);
    if (reqNo != -2 && reqNo != self->f128) {
        for (node = self->bgmHead; node != 0; node = node->next) {
            float time = 30.0f;
            int longFade;
            /* built again on each pass (0x2D0F58), so taken inside the loop */
            GameWork *work = &D_007474A0;

            if (node->state2 != CSND_BGM_NODE_FINISHED && node->reqNo != reqNo) {
                if (ROOM_AREA(work->room) == 8 && reqNo != 10 && reqNo != 1
                    && node->reqNo != 0x2E && reqNo != 0x1B) {
                    cSndBgmNode_FadeOut(node, 10.0f);
                } else if (!bgmFlag(node, CSND_BGM_FLAG_HELD | CSND_BGM_FLAG_ALL_PAUSED)
                           && func_00373A78(node) == 0) {
                    if (node->reqNo == 1 || node->reqNo == 0x2E) {
                        cSndBgmNode_FadeOut(node, 30.0f);
                        continue;
                    }
                    /* This local is a guess: retail loads unk5F once (0x2D0FCC). Read in the if,
                     * 98 words differ (of 382). */
                    longFade = node->unk5F;
                    if (longFade) {
                        time = 70.0f;
                        self->f134 = 0x32;
                    } else if (node->unk61) {
                        self->f134 = 0x1E;
                        cSndBgmNode_FadeOut(node, 40.0f);
                        continue;
                    } else {
                        self->f134 = 0;
                    }
                    if (reqNo == 10 || reqNo == 1 || node->reqNo == 0x2E || reqNo == 0x1B)
                        cSndBgmNode_SetFlagsFadeOut(node, CSND_BGM_FLAG_HELD, time);
                    else
                        cSndBgmNode_FadeOut(node, time);
                }
            }
        }
        self->f134--;
        if (self->f134 <= 0) {
            int found = 0;

            self->f128 = reqNo;
            self->f134 = 0;
            for (node = self->bgmHead; node != 0; node = node->next) {
                if (node->state2 != CSND_BGM_NODE_FINISHED && node->reqNo == self->f128
                    && node->unk61 == 0
                    && bgmFlag(node, CSND_BGM_FLAG_HELD | CSND_BGM_FLAG_ALL_PAUSED)) {
                    found = 1;
                    if (bgmFlag(node, CSND_BGM_FLAG_ALL_PAUSED))
                        cSndBgmNode_SetFlagsFade(node, CSND_BGM_FLAG_ALL_PAUSED_BACK,
                                                 CSND_BGM_FLAG_ALL_PAUSED, 15.0f);
                    if (bgmFlag(node, CSND_BGM_FLAG_HELD))
                        cSndBgmNode_SetFlagsFade(node, CSND_BGM_FLAG_HELD_BACK, CSND_BGM_FLAG_HELD,
                                                 40.0f);
                }
            }
            if (!found) {
                node = cSnd_AllocBgmNode(self);
                if (node != 0) {
                    cSnd_BgmNodeStart(node, 0, self->f128, 1, 0xFFFFFFFF, 0, 0);
                    UpdateSequenceNodeWeighted_373560(node, -1, 0.0f);
                    cSndBgmNode_FadeIn(node, 40.0f);
                }
            }
        }
    }

    if (D_007474A0.room != 0) {
        if (D_005CB010 == 0) {
            for (node = self->bgmHead; node != 0; node = node->next) {
                if (node->state2 != CSND_BGM_NODE_FINISHED
                    && node->reqNo == 10 && func_00373A78(node) == 0)
                    cSndBgmNode_FadeOut(node, 60.0f);
            }
        }
        if (cSnd_BgmReqFromEnemies(self) == -2
            || (self->bgmState == 1 && (D_007474A0.room == 0x604 || D_007474A0.room == 0x606))) {
            for (node = self->bgmHead; node != 0; node = node->next) {
                if (node->state2 != CSND_BGM_NODE_FINISHED && func_00373A78(node) == 0
                    && (node->reqNo == 1 || node->reqNo == 0x2E || node->reqNo == 0x1B))
                    cSndBgmNode_FadeOut(node, 20.0f);
            }
        }
        if (self->bgmState != 1 && (D_007474A0.room == 0x604 || D_007474A0.room == 0x606)) {
            for (node = self->bgmHead; node != 0; node = node->next) {
                if (node->state2 != CSND_BGM_NODE_FINISHED
                    && func_00373A78(node) == 0 && node->reqNo == 0x26)
                    cSndBgmNode_FadeOut(node, 20.0f);
            }
        }
    }

    if (self->flagsAC & CSND_F_BGM_DUCK) {
        for (node = self->bgmHead; node != 0; node = node->next) {
            if (node->state2 != CSND_BGM_NODE_FINISHED && node->reqNo == self->f128) {
                if (!bgmFlag(node, CSND_BGM_FLAG_HELD) && !bgmFlag(node, CSND_BGM_FLAG_DUCKED)) {
                    cSndBgmNode_FadeTo(node, 0.2f, 10.0f);
                    node->flags = (node->flags | CSND_BGM_FLAG_DUCKED) & ~CSND_BGM_FLAG_UNDUCKED;
                }
            }
        }
    } else {
        for (node = self->bgmHead; node != 0; node = node->next) {
            if (node->state2 != CSND_BGM_NODE_FINISHED && node->reqNo == self->f128) {
                if (!bgmFlag(node, CSND_BGM_FLAG_HELD) && !bgmFlag(node, CSND_BGM_FLAG_UNDUCKED)) {
                    cSndBgmNode_FadeTo(node, 1.0f, 10.0f);
                    node->flags = (node->flags | CSND_BGM_FLAG_UNDUCKED) & ~CSND_BGM_FLAG_DUCKED;
                }
            }
        }
    }
}
