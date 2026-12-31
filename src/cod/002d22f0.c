/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/capVu0.h"
#include "godhand/cBgmData.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/cGameObj.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/HitNode.h"
#include "godhand/lineGeom.h"
#include "godhand/criStm.h"
#include "godhand/newlibStdlib.h"
#include "godhand/player.h"
#include "godhand/seqNode.h"

#define BGM_HIT_VERSION     1.3f

/* Sets volume scale 0's target and step. The helper is our guess: action 1 loads both before it
 * stores the step, then the target (0x2D2600 to 0x2D2610). With its two stores written out, 4 words
 * differ (of 585) target first and 2 step first. */
static inline void cSnd_setScale(cSnd *self, float target, float step)
{
    self->scaleTarget[0] = target;
    self->scaleStep[0] = step;
}

/* Clears a node's flag bits. The helper is our guess. Retail masks twice, with the bit cleared
 * here and then CSND_BGM_MASK_HELD (0x2D2AFC, 0x2D2B00); written out on the field the two masks
 * fold and 92 words differ (of 585). */
static inline void bgmNode_clearFlag(cSndBgmNode *node, unsigned int bit)
{
    node->flags &= ~bit;
}

/* Whether the player is outside the area. Retail reads the state's low byte and tests the
 * inverted bit (0x2D24A0 to 0x2D24B0). The helper is our guess; written as an "is inside" test it
 * gives 582 for 585 instructions, on the whole word 4 words differ (of 585), and on a one-bit
 * field in the union, which reads the word, 4 words differ too. */
static inline int bgmEnt_isOut(const cBgmHitEnt *ent)
{
    return !(ent->state.low & CBGM_HIT_STATE_IN);
}

/* The per-frame step of the BGM areas. First resets the attribute word to the default, flagsAC to
 * flagsB0 and volume scale 0's target and step. Returns there with no hit table, a table whose tag
 * or version is wrong (dropped), an event running, no player or no areas. Else marks which areas
 * the player is in, entered or left, and runs each area's action:
 *   0  inside: set, add or clear bit prm[0] of the attribute word (prm[1] 0, 1, 2)
 *   1  inside: volume scale 0 goes to prm[0] by prm[1]
 *   2  entered: BGM level bank prm[0], request prm[1], weight prm[2], time prm[3]; left: none
 *   3  entered: start a new BGM node, bank prm[0], request prm[1]
 *   4  inside: as 0 on the default word, which then becomes the current one
 *   5  entered: set or clear (prm[1]) the hit flag of the areas with id prm[0]
 *   6  inside: play node prm[0], prm[1] (started if missing), weighted
 *      1 - distance / corner[1].x + prm[3], kept in (0, 1]; entering fades it in over prm[2] and,
 *      with unk3C, fades the other nodes out. Left, and no action 6 area of its group unk3D holds
 *      the player: the other nodes come back and it fades out
 *   7  inside: set (prm[1] 1) or clear bit prm[0] of the bit array at flagsAC */
__attribute__((section(".text.func_002D22F0")))
void func_002D22F0(cSnd *self)
{
    cGameObj *player;
    cBgmHitEnt *ent;
    int n;
    unsigned int mask;
    int i;
    int j;

    self->bgmAttrPrev = self->bgmAttr;
    self->flagsAC = self->flagsB0;
    self->bgmAttr = self->bgmDefAttr;
    cSnd_setScale(self, self->f9C, self->unkA0);
    if (self->hit == 0) {
        return;
    }
    if (func_003A5678(self->hit->magic, D_0044D100) != 0) {
        self->hit = 0;
        return;
    }
    if (self->hit->version != BGM_HIT_VERSION) {
        self->hit = 0;
        return;
    }
    if (GAMEWORK_AT(flags5E4) & SYSFLAG_EVENT_RUNNING) {
        return;
    }
    player = Getplayer();
    if (player == 0) {
        return;
    }

    n = self->hit->entNum;
    ent = self->hit->ent;
    if (n == 0) {
        return;
    }
    mask = 0;
    for (i = 0; i < n; i++, ent++) {
        /* cast: the entry starts with a HitNode's shape (cBgmData.h) */
        if (HitNode_dispatchByKind((HitNode *)ent, player->pos, 1) == 0) {
            if (ent->state.all & CBGM_HIT_STATE_IN) {
                ent->state.all = CBGM_HIT_STATE_LEAVE;
            } else {
                ent->state.all = 0;
            }
        } else {
            if (ent->state.all & CBGM_HIT_STATE_IN) {
                ent->state.all = CBGM_HIT_STATE_IN;
            } else {
                ent->state.all = CBGM_HIT_STATE_IN | CBGM_HIT_STATE_ENTER;
            }
            if (ent->action == 6 && ent->unk3D != 0) {
                mask |= 1 << ent->unk3D;
            }
        }
    }

    ent = self->hit->ent;
    /* a second counter: with i used again, 10 words differ (of 585) */
    for (j = 0; j < n; j++, ent++) {
        switch (ent->action) {
        case 0:
            if (!bgmEnt_isOut(ent)) {
                switch (ent->prm[1].i) {
                case 0:
                    cSnd_SetBgmAttr(self, 1 << ent->prm[0].i, 0.0f);
                    break;
                case 1:
                    cSnd_AddBgmAttr(self, 1 << ent->prm[0].i);
                    break;
                case 2:
                    cSnd_ClearBgmAttr(self, 1 << ent->prm[0].i);
                    break;
                }
            }
            break;
        case 4:
            if (!bgmEnt_isOut(ent)) {
                switch (ent->prm[1].i) {
                case 0:
                    cSnd_SetBgmDefAttr(self, 1 << ent->prm[0].i, 0.0f);
                    break;
                case 1:
                    cSnd_AddBgmDefAttr(self, 1 << ent->prm[0].i);
                    break;
                case 2:
                    cSnd_ClearBgmDefAttr(self, 1 << ent->prm[0].i);
                    break;
                }
                cSnd_SetBgmAttr(self, self->bgmDefAttr, 0.0f);
            }
            break;
        case 1:
            if (!bgmEnt_isOut(ent)) {
                cSnd_setScale(self, ent->prm[0].f, ent->prm[1].f);
            }
            break;
        case 2:
            if (ent->state.all & CBGM_HIT_STATE_ENTER) {
                cSnd_SetBgmLevel(self, ent->prm[0].i, ent->prm[1].i, ent->prm[2].i,
                                 ent->prm[3].f);
            } else if (ent->state.all & CBGM_HIT_STATE_LEAVE) {
                cSnd_SetBgmLevel(self, -1, -2, -1, 0.0f);
            }
            break;
        case 3:
            if (ent->state.all & CBGM_HIT_STATE_ENTER) {
                cSndBgmNode *node = cSnd_AllocBgmNode(self);

                if (node != 0) {
                    cSnd_BgmNodeStart(node, ent->prm[0].i, ent->prm[1].i, 1, 0xFFFFFFFF, 0, 0);
                }
            }
            break;
        case 5:
            if (ent->state.all & CBGM_HIT_STATE_ENTER) {
                cSnd_BgmHitBeSet(self, ent->prm[1].b, ent->prm[0].s);
            }
            break;
        case 6: {
            cSndBgmNode *node = cSnd_FindBgmNode(self, ent->prm[0].i, ent->prm[1].i);
            cSndBgmNode *other;

            if (ent->state.all & (CBGM_HIT_STATE_IN | CBGM_HIT_STATE_ENTER)) {
                int entered = 0;
                float dist;
                float w;
                int mode;
                cVec a;
                cVec b;
                cVec at;
                CVEC_TEMPS;

                if (node == 0) {
                    node = cSnd_AllocBgmNode(self);
                    cSnd_BgmNodeStart(node, ent->prm[0].i, ent->prm[1].i, 1, 0xFFFFFFFF, 1, 0);
                    UpdateSequenceNodeWeighted_373560(node, -1, 0.0f);
                }
                if (ent->state.all & CBGM_HIT_STATE_ENTER) {
                    if (ent->unk3C != 0) {
                        for (other = self->bgmHead; other != 0; other = other->next) {
                            if (other != node) {
                                other->flags |= CSND_BGM_FLAG_AREA_FADED;
                                if (other->state2 != CSND_BGM_NODE_FINISHED) {
                                    cSndBgmNode_FadeOut(other, ent->prm[2].f);
                                }
                            }
                        }
                    }
                    cSndBgmNode_FadeIn(node, ent->prm[2].f);
                    entered = 1;
                }
                dist = 1.0e6f;
                CVEC_ZERO(a);
                CVEC_ZERO(b);
                CVEC_ZERO(at);
                mode = ent->unk3F;
                if (mode == 0) {
                    switch (ent->flags & HITNODE_KIND_MASK) {
                    case HITNODE_KIND_QUAD: {
                        /* retail sums the four corners and never divides by four */
                        float cx = 0.0f;
                        float cz = 0.0f;
                        int k;

                        mode = 2;
                        for (k = 0; k < 4; k++) {
                            cx += ent->corner[k].x;
                            cz += ent->corner[k].z;
                        }
                        cVec_set4(&a, cx, ent->yLo, cz, 1.0f);
                        cVec_set4(&b, cx, ent->yHi, cz, 1.0f);
                        break;
                    }
                    case 2:
                        mode = 2;
                        cVec_set4(&a, ent->corner[0].x, ent->yLo, ent->corner[0].z, 1.0f);
                        cVec_set4(&b, ent->corner[0].x, ent->yHi, ent->corner[0].z, 1.0f);
                        break;
                    case 4:
                        mode = 1;
                        cVec_set4(&a, ent->corner[0].x, ent->yLo, ent->corner[0].z, 1.0f);
                        break;
                    }
                } else {
                    cVec_set4(&a, ent->segA[0], ent->segA[1], ent->segA[2], 1.0f);
                    cVec_set4(&b, ent->segB[0], ent->segB[1], ent->segB[2], 1.0f);
                }
                switch (ent->unk3E) {
                case 0:
                    CVEC_ASSIGN(at, &D_005CAFF0[0]->eye);
                    break;
                case 1:
                    CVEC_ASSIGN(at, player->pos);
                    break;
                }
                switch (mode) {
                case 2:
                    dist = GetDistCalcPointSegment(&a, &b, &at, 0);
                    break;
                case 1:
                    CVEC_SET_SUB_BOUND_VIA_T(a, &a, &at);
                    dist = __builtin_sqrtf(capVu0LengthSq(&a));
                    break;
                }
                w = 1.0f - dist / ent->corner[1].x + ent->prm[3].f;
                if (w <= 0.0f) {
                    w = 0.01f;
                }
                if (1.0f < w) {
                    w = 1.0f;
                }
                SetSequenceBlendWeight_3739A0(node, entered, w);
            } else if ((ent->state.all & CBGM_HIT_STATE_LEAVE) && !(mask & (1 << ent->unk3D))) {
                if (ent->unk3C != 0) {
                    for (other = self->bgmHead; other != 0; other = other->next) {
                        if (other != node && (other->flags & CSND_BGM_FLAG_AREA_FADED)) {
                            bgmNode_clearFlag(other, CSND_BGM_FLAG_AREA_FADED);
                            if (!(other->flags & CSND_BGM_MASK_HELD)
                                && other->state2 != CSND_BGM_NODE_FINISHED) {
                                cSndBgmNode_FadeIn(other, ent->prm[2].f);
                            }
                        }
                    }
                }
                if (node != 0) {
                    ClearFlagBits_373858(node, 8);
                    cSndBgmNode_FadeOut(node, ent->prm[2].f);
                }
            }
            break;
        }
        case 7:
            if (!bgmEnt_isOut(ent)) {
                if (ent->prm[1].b == 1) {
                    SetBitArray(&self->flagsAC, ent->prm[0].i);
                } else {
                    ClrBitArray(&self->flagsAC, ent->prm[0].i);
                }
            }
            break;
        }
    }
}
