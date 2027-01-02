/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cObjBase.h"
#include "godhand/effectPos.h"

#define EM_FLAGS2_TEX_SWAP  0x04400000  /* emFlags2: either bit turns the texture exchange on */
#define EM_FLAGS2_SWAP_FX   0x00800000  /* emFlags2: the swap effect is running */
#define EM_FLAGS2_HAND2_OFF 0x00000200  /* emFlags2: the second hand's pose is not shown */

/* Hide or show the mesh of a name, if the model has it. mesh is the function's variable. Macros: as
 * inline functions, 84 words differ (of 830). (cModel *): cEm00 starts with a cModel. */
#define EM_MESH_HIDE(self, name)                                                    \
    if ((mesh = cModel_getMeshPtr_14B730((cModel *)(self), (name))) != 0)           \
        mesh->dispFlags |= CMODEL_NODE_HIDE

#define EM_MESH_SHOW(self, name)                                                    \
    if ((mesh = cModel_getMeshPtr_14B730((cModel *)(self), (name))) != 0)           \
        mesh->dispFlags &= ~CMODEL_NODE_HIDE

/* The seqFlags bits of each hand's pose: the low bit gives pose 1, the
 * high bit pose 2, both pose 3. */
#define EM_HAND_A_LO    0x80
#define EM_HAND_A_HI    0x8000
#define EM_HAND_B_LO    0x40
#define EM_HAND_B_HI    0x4000

/* Show the meshes that go with the enemy's number and state.
 * - Numbers 0x20B, 0x260, 0x264, 0x265 and 0x26A: nothing.
 * - 0x256 and 0x27E: with a TEX_SWAP bit of emFlags2 set, the texture exchange, and once effect
 *   0xAE, 1 (0x256) or 0, 0x72 (0x27E); otherwise the exchange is off and KillEffect(1, 2) is
 *   called once.
 * - The six hand meshes (unk1774, unk1780) are hidden.
 * - 0x276 hides D_00445228 and goes on as 0x275: eleven meshes are hidden, then shown by
 *   emFlags2 (0x200; 0x80, else 0x100 with unk1869 counting up to four, else by 0x10000),
 *   and D_00445278 and D_00445280 are always shown.
 * - 0x223 sets eight meshes and returns; 0x242 to 0x244 show unk1774[1] and unk1780[1] and
 *   return.
 * - 0x252 hides four meshes; 0x256 and 0x27E hide D_004452C8 and D_004452D0.
 * - Then one mesh per hand is shown for its pose: the first hand unless emFlags2 has 0x80,
 *   0x100 or 0x10000, the second unless it has 0x200. unk17C3 picks which pair of seqFlags
 *   bits drives which hand. 0x252 also shows one mesh per pose (first hand: poses 0 and 1;
 *   second hand: 0 and 1). */
__attribute__((section(".text.func_00268DC8")))
void func_00268DC8(cEm00 *self)
{
    cEffectParam param;
    cModelNode *mesh;
    unsigned int pose;
    int shown;              /* whether a hand's mesh is shown for its pose */

    cEffectParam_init(&param);
    param.size = self->scale.y;
    param.unk70 = 0;
    param.unk72 = 0;
    param.unk74 = 0;
    param.unk78 = 0;

    switch (self->emNo) {
    case 0x20B:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x26A:
        return;
    }

    switch (self->emNo) {
    case 0x256:
        if (self->emFlags2 & EM_FLAGS2_TEX_SWAP) {
            self->texFlags |= CMODEL_TEX_EXCHANGE;
            /* (cModel *): cEm00 starts with cModel's fields. (void *), (cTexTable *): the
             * texture set and the record's address are ints here */
            cModel_setTextureExchange((cModel *)self, (void *)self->texSet,
                                      (cTexTable *)EM_RES_REC(EM_RES(self), 0x84), 0);
            if (!(self->emFlags2 & EM_FLAGS2_SWAP_FX)) {
                self->emFlags2 |= EM_FLAGS2_SWAP_FX;
                /* (cObj *), here and below: cEm00 starts with a cObj */
                SetEffect(0xAE, 1, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
            }
        } else {
            self->texFlags &= ~CMODEL_TEX_EXCHANGE;
            if (self->emFlags2 & EM_FLAGS2_SWAP_FX) {
                self->emFlags2 &= ~EM_FLAGS2_SWAP_FX;
                KillEffect(self, 1, 2);
            }
        }
        break;
    case 0x27E:
        if (self->emFlags2 & EM_FLAGS2_TEX_SWAP) {
            self->texFlags |= CMODEL_TEX_EXCHANGE;
            /* (cModel *), (void *), (cTexTable *): as for 0x256 */
            cModel_setTextureExchange((cModel *)self, (void *)self->texSet,
                                      (cTexTable *)EM_RES_REC(EM_RES(self), 0x90), 0);
            if (!(self->emFlags2 & EM_FLAGS2_SWAP_FX)) {
                self->emFlags2 |= EM_FLAGS2_SWAP_FX;
                SetEffect(0, 0x72, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
            }
        } else {
            self->texFlags &= ~CMODEL_TEX_EXCHANGE;
            if (self->emFlags2 & EM_FLAGS2_SWAP_FX) {
                self->emFlags2 &= ~EM_FLAGS2_SWAP_FX;
                KillEffect(self, 1, 2);
            }
        }
        break;
    }

    if (self->unk1774[0] != 0)
        self->unk1774[0]->dispFlags |= CMODEL_NODE_HIDE;
    if (self->unk1774[1] != 0)
        self->unk1774[1]->dispFlags |= CMODEL_NODE_HIDE;
    if (self->unk1774[2] != 0)
        self->unk1774[2]->dispFlags |= CMODEL_NODE_HIDE;
    if (self->unk1780[0] != 0)
        self->unk1780[0]->dispFlags |= CMODEL_NODE_HIDE;
    if (self->unk1780[1] != 0)
        self->unk1780[1]->dispFlags |= CMODEL_NODE_HIDE;
    if (self->unk1780[2] != 0)
        self->unk1780[2]->dispFlags |= CMODEL_NODE_HIDE;

    switch (self->emNo) {
    case 0x276:
        EM_MESH_HIDE(self, D_00445228);
        /* fall through */
    case 0x275:
        EM_MESH_HIDE(self, D_00445230);
        EM_MESH_HIDE(self, D_00445238);
        EM_MESH_HIDE(self, D_00445240);
        EM_MESH_HIDE(self, D_00445248);
        EM_MESH_HIDE(self, D_00445250);
        EM_MESH_HIDE(self, D_00445258);
        EM_MESH_HIDE(self, D_00445260);
        EM_MESH_HIDE(self, D_00445268);
        EM_MESH_HIDE(self, D_00445270);
        EM_MESH_HIDE(self, D_00445278);
        EM_MESH_HIDE(self, D_00445280);
        if (self->emFlags2 & 0x200) {
            EM_MESH_SHOW(self, D_00445228);
            EM_MESH_SHOW(self, D_00445268);
            EM_MESH_SHOW(self, D_00445270);
        }
        /* Each arm shows D_00445278 and D_00445280 itself. Retail has that code once (0x269574),
         * but keeps the two names' upper halves in registers ($s3, $s4) and loads D_00445230's
         * again (0x269400): with one use after the chain the compiler keeps D_00445230's instead,
         * and the count is 831 for 830 instructions. */
        if (self->emFlags2 & 0x80) {
            EM_MESH_SHOW(self, D_00445258);
            EM_MESH_SHOW(self, D_00445260);
            EM_MESH_SHOW(self, D_00445278);
            EM_MESH_SHOW(self, D_00445280);
        } else if (self->emFlags2 & 0x100) {
            EM_MESH_SHOW(self, D_00445230);
            if (self->unk1869 > 0) {
                EM_MESH_SHOW(self, D_00445238);
            }
            if (self->unk1869 >= 2) {
                EM_MESH_SHOW(self, D_00445240);
            }
            if (self->unk1869 >= 3) {
                EM_MESH_SHOW(self, D_00445248);
            }
            if (self->unk1869 >= 4) {
                EM_MESH_SHOW(self, D_00445250);
            }
            EM_MESH_SHOW(self, D_00445278);
            EM_MESH_SHOW(self, D_00445280);
        } else {
            if (!(self->emFlags2 & 0x10000)) {
                EM_MESH_SHOW(self, D_00445268);
                EM_MESH_SHOW(self, D_00445270);
            }
            EM_MESH_SHOW(self, D_00445278);
            EM_MESH_SHOW(self, D_00445280);
        }
        break;
    case 0x223:
        EM_MESH_SHOW(self, D_00445288);
        EM_MESH_HIDE(self, D_00445290);
        EM_MESH_SHOW(self, D_00445298);
        EM_MESH_HIDE(self, D_004452A0);
        EM_MESH_SHOW(self, D_004452A8);
        EM_MESH_HIDE(self, D_004452B0);
        EM_MESH_SHOW(self, D_004452B8);
        EM_MESH_HIDE(self, D_004452C0);
        return;
    case 0x242:
    case 0x243:
    case 0x244:
        if (self->unk1774[1] != 0)
            self->unk1774[1]->dispFlags &= ~CMODEL_NODE_HIDE;
        if (self->unk1780[1] != 0)
            self->unk1780[1]->dispFlags &= ~CMODEL_NODE_HIDE;
        return;
    case 0x252:
        EM_MESH_HIDE(self, D_00445208);
        EM_MESH_HIDE(self, D_00445210);
        EM_MESH_HIDE(self, D_00445218);
        EM_MESH_HIDE(self, D_00445220);
        break;
    case 0x256:
    case 0x27E:
        EM_MESH_HIDE(self, D_004452C8);
        EM_MESH_HIDE(self, D_004452D0);
        break;
    }

    shown = 1;
    if (self->emFlags2 & 0x80)
        shown = 0;
    if (self->emFlags2 & 0x100)
        shown = 0;
    if (self->emFlags2 & 0x10000)
        shown = 0;
    if (shown) {
        pose = 0;
        if (self->unk17C3 != 0) {
            if (self->seqFlags & EM_HAND_A_LO)
                pose = 1;
            if (self->seqFlags & EM_HAND_A_HI)
                pose = 2;
            if ((self->seqFlags & EM_HAND_A_LO) && (self->seqFlags & EM_HAND_A_HI))
                pose = 3;
        } else {
            if (self->seqFlags & EM_HAND_B_LO)
                pose = 1;
            if (self->seqFlags & EM_HAND_B_HI)
                pose = 2;
            if ((self->seqFlags & EM_HAND_B_LO) && (self->seqFlags & EM_HAND_B_HI))
                pose = 3;
        }
        switch (pose) {
        case 0:
        default:
            if (self->unk1774[0] != 0)
                self->unk1774[0]->dispFlags &= ~CMODEL_NODE_HIDE;
            break;
        case 1:
            if (self->unk1774[1] != 0)
                self->unk1774[1]->dispFlags &= ~CMODEL_NODE_HIDE;
            break;
        case 2:
            if (self->unk1774[2] != 0)
                self->unk1774[2]->dispFlags &= ~CMODEL_NODE_HIDE;
            break;
        case 3:
            EM_MESH_SHOW(self, D_004452C8);
            break;
        }
        if (self->emNo == 0x252) {
            /* The default's code comes first (0x269914). With case 1 first, 832 for 830
             * instructions. */
            switch (pose) {
            case 0:
            default:
                EM_MESH_SHOW(self, D_00445208);
                break;
            case 1:
                EM_MESH_SHOW(self, D_00445210);
                break;
            case 2:
            case 3:
                break;
            }
        }
    }

    shown = 1;
    if (self->emFlags2 & EM_FLAGS2_HAND2_OFF)
        shown = 0;
    if (shown) {
        pose = 0;
        if (self->unk17C3 != 0) {
            if (self->seqFlags & EM_HAND_B_LO)
                pose = 1;
            if (self->seqFlags & EM_HAND_B_HI)
                pose = 2;
            if ((self->seqFlags & EM_HAND_B_LO) && (self->seqFlags & EM_HAND_B_HI))
                pose = 3;
        } else {
            if (self->seqFlags & EM_HAND_A_LO)
                pose = 1;
            if (self->seqFlags & EM_HAND_A_HI)
                pose = 2;
            if ((self->seqFlags & EM_HAND_A_LO) && (self->seqFlags & EM_HAND_A_HI))
                pose = 3;
        }
        switch (pose) {
        case 0:
        default:
            if (self->unk1780[0] != 0)
                self->unk1780[0]->dispFlags &= ~CMODEL_NODE_HIDE;
            break;
        case 1:
            if (self->unk1780[1] != 0)
                self->unk1780[1]->dispFlags &= ~CMODEL_NODE_HIDE;
            break;
        case 2:
            if (self->unk1780[2] != 0)
                self->unk1780[2]->dispFlags &= ~CMODEL_NODE_HIDE;
            break;
        case 3:
            EM_MESH_SHOW(self, D_004452D0);
            break;
        }
        if (self->emNo == 0x252) {
            switch (pose) {
            case 0:
            default:
                EM_MESH_SHOW(self, D_00445218);
                break;
            case 1:
                EM_MESH_SHOW(self, D_00445220);
                break;
            case 2:
                break;
            }
        }
    }
}
