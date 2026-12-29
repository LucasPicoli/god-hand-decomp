/* sn-2.95.3-136 matched TU. */
#include "godhand/cEma6.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cObjBase.h"

extern char D_00448F50[];               /* "RH_03" */
extern char D_00448F70[];               /* "LH_03" */
extern char D_0044A2B0[];               /* "magic-h" */
extern char D_0044A2B8[];               /* "misso_h" */
extern char D_0044A2C0[];               /* "misso_1" */
extern char D_0044A2C8[];               /* "misso_2" */
extern char D_0044A2D0[];               /* "misso_3" */
extern char D_0044A2D8[];               /* "misso_4" */
extern char D_0044A2E0[];               /* "dolil1" */
extern char D_0044A2E8[];               /* "dolil2" */
extern char D_0044A2F0[];               /* "Z_te_DR" */
extern char D_0044A2F8[];               /* "A_te_DR" */
extern char D_0044A300[];               /* "Z_te_DL" */
extern char D_0044A308[];               /* "A_te_DL" */
extern char D_0044A310[];               /* "RH_00a" */
extern char D_0044A318[];               /* "RH_01a" */
extern char D_0044A320[];               /* "LH_00a" */
extern char D_0044A328[];               /* "LH_01a" */

/* (cModel *): an enemy starts with cModel's fields. */
#define MESH(self, name) cModel_getMeshPtr_14B730((cModel *)(self), name)

/* n = which of a hand's four meshes to show: 0, or 1 for the first seqFlags bit, 2 for the second,
 * 3 for both. The bits are (a, b) while motionFlags & 2 is set, else (c, d) (0x28DD64-0x28DDC8).
 * Steering: low is set before the motionFlags test and copied to n, as retail does (li a3,1 at
 * 0x28DD6C, move a0,a3 at 0x28DDB4); without low, 496 for 504 instructions. A macro because the
 * inline forms don't match: the bits as parameters, 487 for 504 instructions; one inline per bit
 * order, 503. */
#define MESH_PICK(n, obj, a, b, c, d)                                   \
    {                                                                   \
        unsigned int low = 1;                                           \
        if ((obj).motionFlags & 2) {                                    \
            if (!((obj).seqFlags & (a))) low = 0;                       \
            n = low;                                                    \
            if ((obj).seqFlags & (b)) n = 2;                            \
            if (((obj).seqFlags & (a)) && ((obj).seqFlags & (b))) n = 3; \
        } else {                                                        \
            if (!((obj).seqFlags & (c))) low = 0;                       \
            n = low;                                                    \
            if ((obj).seqFlags & (d)) n = 2;                            \
            if (((obj).seqFlags & (c)) && ((obj).seqFlags & (d))) n = 3; \
        }                                                               \
    }

/* Shows the hand meshes the current motion asks for and hides the others; mesh[0..3] are the right
 * hand's RH_00 to RH_03, mesh[4..7] the left's LH_00 to LH_03 (func_0028B190).
 * Enemies 0x20B, 0x260, 0x264, 0x265 and 0x26A are left alone. For the rest it hides meshes 0 to 2
 * of each hand, then by enemy: 0x276 hides magic-h, and 0x275 and 0x276 the misso, dolil and te
 * meshes, showing the four te ones again; 0x242 to 0x244 show mesh 1 of each hand and stop; 0x252
 * hides its RH_00a, RH_01a, LH_00a and LH_01a; 0x256 hides RH_03 and LH_03. setData.flags bits 0
 * to 3 then add seqFlags 0x40, 0x4000, 0x80 and 0x8000, and MESH_PICK picks each hand's mesh.
 * Enemy 0x252 also shows the "a" mesh for picks 0 and 1; for pick 3 the right hand shows none
 * (0x28DE38) but the left shows LH_00a (0x28DF60). */
__attribute__((section(".text.func_0028D7E8")))
void func_0028D7E8(cEma6 *self)
{
    cEffectParam param;
    /* Steering: with the lookups passed straight to cModelNode_hide and cModelNode_show, 503 for
     * 504 instructions. */
    cModelNode *mesh;
    unsigned int n;

    /* retail builds an effect parameter block it never passes on */
    cEffectParam_init(&param);
    param.size = self->base.scale.y;
    param.unk70 = 0;
    param.unk72 = 0;
    param.unk74 = 0;
    param.unk78 = 0;

    switch (self->base.emNo) {
    case 0x20B:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x26A:
        return;
    }
    cModelNode_hide(self->mesh[0]);
    cModelNode_hide(self->mesh[1]);
    cModelNode_hide(self->mesh[2]);
    cModelNode_hide(self->mesh[4]);
    cModelNode_hide(self->mesh[5]);
    cModelNode_hide(self->mesh[6]);

    switch (self->base.emNo) {
    case 0x276:
        mesh = MESH(self, D_0044A2B0);
        cModelNode_hide(mesh);
        /* fall through */
    case 0x275:
        mesh = MESH(self, D_0044A2B8);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A2C0);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A2C8);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A2D0);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A2D8);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A2E0);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A2E8);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A2F0);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A2F8);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A300);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A308);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A2F0);
        cModelNode_show(mesh);
        mesh = MESH(self, D_0044A2F8);
        cModelNode_show(mesh);
        mesh = MESH(self, D_0044A300);
        cModelNode_show(mesh);
        mesh = MESH(self, D_0044A308);
        cModelNode_show(mesh);
        break;
    case 0x242:
    case 0x243:
    case 0x244:
        cModelNode_show(self->mesh[1]);
        cModelNode_show(self->mesh[5]);
        return;
    case 0x252:
        mesh = MESH(self, D_0044A310);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A318);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A320);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_0044A328);
        cModelNode_hide(mesh);
        break;
    case 0x256:
        mesh = MESH(self, D_00448F50);
        cModelNode_hide(mesh);
        mesh = MESH(self, D_00448F70);
        cModelNode_hide(mesh);
        break;
    }

    if (self->setData.flags & 1) {
        self->base.seqFlags |= 0x40;
    }
    if (self->setData.flags & 2) {
        self->base.seqFlags |= 0x4000;
    }
    if (self->setData.flags & 4) {
        self->base.seqFlags |= 0x80;
    }
    if (self->setData.flags & 8) {
        self->base.seqFlags |= 0x8000;
    }

    /* Kept labels: without the four "case 0:" beside default below, 508 for 504 instructions. */
    MESH_PICK(n, self->base, 0x80, 0x8000, 0x40, 0x4000);
    switch (n) {
    case 0:
    default:
        cModelNode_show(self->mesh[0]);
        break;
    case 1:
        cModelNode_show(self->mesh[1]);
        break;
    case 2:
        cModelNode_show(self->mesh[2]);
        break;
    case 3:
        cModelNode_show(self->mesh[3]);
        break;
    }
    if (self->base.emNo == 0x252) {
        switch (n) {
        case 0:
        default:
            mesh = MESH(self, D_0044A310);
            cModelNode_show(mesh);
            break;
        case 1:
            mesh = MESH(self, D_0044A318);
            cModelNode_show(mesh);
            break;
        case 2:
        case 3:
            break;
        }
    }

    MESH_PICK(n, self->base, 0x40, 0x4000, 0x80, 0x8000);
    switch (n) {
    case 0:
    default:
        cModelNode_show(self->mesh[4]);
        break;
    case 1:
        cModelNode_show(self->mesh[5]);
        break;
    case 2:
        cModelNode_show(self->mesh[6]);
        break;
    case 3:
        cModelNode_show(self->mesh[7]);
        break;
    }
    if (self->base.emNo == 0x252) {
        switch (n) {
        case 0:
        default:
            mesh = MESH(self, D_0044A320);
            cModelNode_show(mesh);
            break;
        case 1:
            mesh = MESH(self, D_0044A328);
            cModelNode_show(mesh);
            break;
        case 2:
            break;
        }
    }
}
