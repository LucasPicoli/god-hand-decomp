/* sn-2.95.3-136 matched TU. */
/* sn-2.95.3-136, SN C++: the part's range test takes const int & bounds through cOmBase_inRange
 * (slti at 0x272E54, then andi 0xFF at 0x272E68), which plain C has not; with
 * cOmBase_childAtIdx, 276 for 278 instructions. */
extern "C" {

#include "godhand/cEm00.h"
#include "godhand/cModel.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/cModelFn.h"
#include "godhand/angle.h"
#include "godhand/cOmBase.h"
#include "godhand/globals.h"
#include "godhand/mtx.h"

/* CVEC_INIT_MUL_S with the returned copy read through t_, as operator* reads its returned copy:
 * retail 0x272EC8 addiu $a0,$sp,0x80. With CVEC_INIT_MUL_S here, 15 words differ (of 278); with
 * this form at the second multiply too (0x2730A8), 279 for 278 instructions. */
#define CVEC_INIT_MUL_S_BOUND(r, a, s)                          \
    {                                                           \
        float s_ = (s);                                         \
        cVec *a_ = (a);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, s_);                       \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* Child number idx of b, or 0 when idx is out of range; *frame gets the child count.
 * cOmBase_childAtIdx here gives 276 for 278 instructions. */
static __inline__ cOmBase *childAtRange(cOmBase *b, int *frame, int idx)
{
    int n;

    *frame = n = b->partNum;
    if (cOmBase_inRange(idx, 0, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* Moves the part func_002726F8 threw off an enemy (it sets emFlags bit 30 at 0x272DB4); does
 * nothing while the bit is clear, for enemies not listed, or when the part is missing. The part
 * moves by its velocity (the vector anchor points at) times speedRate. When a line cast from 0.2
 * above its old height to 10 below its new one hits and the part is less than 0.15 above the hit,
 * it is put 0.15 above it, and then either stops, with the enemy's rotAdd cleared (vertical speed
 * under 4 * unk170C), or bounces: velocity times 0.6, y reversed, rotAdd.x times -0.5, rotAdd.y
 * and z cleared. It turns by rotAdd times speedRate. Once it is more than 3.0 above the enemy,
 * meshes are hidden: tintMesh[2] (not on 0x244), "eyeP2" on 0x204, "MOHI_01" on 0x201 and 0x228,
 * "UP_AFRO" on 0x244. */
__attribute__((section(".text.func_00272DD8")))
void func_00272DD8(cEm00 *self)
{
    int frame[3];                       /* childAtRange's dead count store, sp+0x30 (0x272E5C) */
    int idx;
    cParts *part;
    cVec from;
    cVec to;
    cVec hit;
    CVEC_TEMPS;
    float vy;
    cModelNode *mesh;

    if ((self->emFlags & 0x40000000) == 0)
        return;
    switch (self->emNo) {
    case 0x200:
    case 0x201:
    case 0x202:
    case 0x203:
    case 0x204:
    case 0x205:
    case 0x207:
    case 0x216:
    case 0x224:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x23A:
    case 0x240:
    case 0x241:
    case 0x242:
    case 0x243:
    case 0x24A:
    case 0x24B:
        idx = 0x1D;
        break;
    case 0x20A:
    case 0x20C:
    case 0x20D:
    case 0x218:
    case 0x244:
    case 0x245:
    case 0x246:
    case 0x247:
        idx = 0x1E;
        break;
    case 0x206:
        idx = 0x1F;
        break;
    default:
        return;
    }
    /* (cOmBase *): an enemy starts with cOmBase's fields; (cParts *): its children are parts. */
    part = (cParts *)childAtRange((cOmBase *)self, frame, idx);
    if (part == 0)
        return;
    CVEC_ZERO(from);
    CVEC_ZERO(to);
    CVEC_ZERO(hit);
    cVec_copy3(&from, part->pos);
    from.y += 0.2f;
    CVEC_INIT_MUL_S_BOUND(ret_, part->anchor, self->speedRate);
    CVEC_ADD_TO(*part->pos, &ret_);
    cVec_copy3(&to, part->pos);
    from.x = to.x;
    from.z = to.z;
    to.y -= 10.0f;
    if (ChkLine(&from, &to, &hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1) == 1
        && part->pos->y < hit.y + 0.15f) {
        part->pos->y = hit.y + 0.15f;
        /* absf here: 279 for 278 instructions */
        vy = part->anchor->y;
        if (vy < 0.0f)
            vy = -vy;
        if (vy < self->unk170C * 4.0f) {
            part->anchor->x = 0.0f;
            part->anchor->y = 0.0f;
            part->anchor->z = 0.0f;
            self->rotAdd.x = 0.0f;
            self->rotAdd.y = 0.0f;
            self->rotAdd.z = 0.0f;
        } else {
            part->anchor->x *= 0.6f;
            part->anchor->y *= -0.6f;
            part->anchor->z *= 0.6f;
            self->rotAdd.x *= -0.5f;
            self->rotAdd.y = 0.0f;
            self->rotAdd.z = 0.0f;
        }
    }
    CVEC_INIT_MUL_S(ret_, &self->rotAdd, self->speedRate);
    {
        /* rot is bound before the add, as retail forms the address (0x2730D0);
         * writing &part->rot at both calls: 7 words differ (of 278) */
        cVec *rot = &part->rot;

        CVEC_ADD_TO(part->rot, &ret_);
        Adjust_theta_vec(&rot->x);
        MtxInitTransVec(part->mtx, &part->pos->x);
        MtxMulRotVec(part->mtx, part->mtx, rot, 0);
    }
    if (self->pos->y + 3.0f < part->pos->y) {
        if (self->emNo != 0x244 && self->tintMesh[2] != 0)
            self->tintMesh[2]->dispFlags |= CMODEL_NODE_HIDE;
        if (self->emNo == 0x204) {
            /* (cModel *): an enemy starts with cModel's fields */
            mesh = cModel_getMeshPtr_14B730((cModel *)self, D_0042CA58);
            if (mesh != 0)
                mesh->dispFlags |= CMODEL_NODE_HIDE;
        }
        switch (self->emNo) {
        case 0x201:
        case 0x228:
            mesh = cModel_getMeshPtr_14B730((cModel *)self, D_0042CA88);
            break;
        case 0x244:
            mesh = cModel_getMeshPtr_14B730((cModel *)self, D_0042CAA8);
            break;
        default:
            return;
        }
        if (mesh != 0)
            mesh->dispFlags |= CMODEL_NODE_HIDE;
    }
}

}
