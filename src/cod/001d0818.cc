/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmWeapon.h"
#include "godhand/cModel.h"
#include "godhand/cSnd.h"
#include "godhand/rand.h"

extern void cModel_calcParts(cModel *self);

/* cOmBase_childAt with the range test built as a flag and masked with 0xFF
 * where it is tested, as retail's andi does. A helper, not cOmBase_childAt:
 * that is 37 words off, and dropping the & 0xFF is 4 words off. */
static __inline__ cOmBase *childAtRange(cOmBase *b, int *frame, int idx, int lo)
{
    int n = b->partNum;

    *frame = n;
    if (cOmBase_inRange(idx, lo, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* Break the weapon. A held weapon first takes its holder's position; then it
 * is let go (no parent, see-through cleared, fully opaque) with fallSpeed
 * 0.091. With no child 0 (the collision body) it stops there. Otherwise the
 * body is put back under the weapon with no rotation, the weapon goes to phase
 * 0xB, its layer 0 meshes are hidden and the broken layer 0x40 shown, it plays
 * the break sound for its actor kind (0x3AF plays two), and each debris child
 * from 1 on gets a random launch velocity and spin, up to the first missing
 * child, at most 7 pieces (COMWEAPON_PIECE_NUM). */
__attribute__((section(".text.cOmWeapon_SetBreak")))
void cOmWeapon_SetBreak(cOmWeapon *self)
{
    int frame[3]; /* 12 bytes at sp+0x0 for the child count's dead stores (sw at 0x1D08A8 and 0x1D0A1C) */
    cOmBase *body;
    cOmWeaponPiece *piece;
    unsigned int i;

    if (self->parent != 0)
        cVec_copy3(&self->base.posA, self->parent->pos);
    self->base.tint.w = 1.0f;
    self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
    self->fallSpeed = 0.091000006f; /* retail's word 0x3DBA5E36, one ulp above 0.091f; 0.091f is 1 word off */
    self->parent = 0;
    body = cOmBase_childAt(&self->base, frame, 0);
    if (body == 0)
        return;
    body->parent = (cParts *)&self->base;
    body->rot.x = 0.0f;
    body->rot.y = 0.0f;
    body->rot.z = 0.0f;
    cModel_calcParts((cModel *)self);
    self->base.mode = 0;
    self->base.step = 0;
    self->base.stepArg = 0;
    self->base.phase = 0xB;
    cOmBase_setMeshDispFromLayer(&self->base, 0, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 1);
    switch (self->base.actorId) {
    case 0x361: /* listed so the jump table starts at 0x361, as retail's does; 2 words off without */
    default:
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x115, (cObj *)self, 0, 0, 0, 0);
        break;
    case 0x362: case 0x36D: case 0x375: case 0x377: case 0x378: case 0x3A8:
    case 0x3A9: case 0x3AA: case 0x3AB: case 0x3AD: case 0x3AE: case 0x3B4:
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x116, (cObj *)self, 0, 0, 0, 0);
        break;
    case 0x363: case 0x380: case 0x3B7:
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x11D, (cObj *)self, 0, 0, 0, 0);
        break;
    case 0x3AF:
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xD4, (cObj *)self, 0, 0, 0, 0);
        /* fallthrough */
    case 0x3B8: case 0x3B9: case 0x3BA:
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x11C, (cObj *)self, 0, 0, 0, 0);
        break;
    }
    for (i = 0; i < COMWEAPON_PIECE_NUM; i++) {
        if (childAtRange(&self->base, frame, i + 1, 0) == 0)
            break;
        piece = &self->piece[i];
        piece->vel[0] = fRand1_1() * 0.3f;
        piece->vel[1] = fRand0_1() * 0.6f;
        piece->vel[2] = fRand1_1() * 0.3f;
        piece->rot[0] = fRand1_1() * 0.5235988f;
        piece->rot[1] = fRand1_1() * 0.5235988f;
        piece->rot[2] = fRand1_1() * 0.5235988f;
    }
}

}
