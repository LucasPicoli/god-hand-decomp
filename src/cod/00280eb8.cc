/* sn-2.95.3-136 matched TU. */
/* SN C++: vec_scale takes a reference. */
extern "C" {

#include "godhand/cGameObj.h"
#include "godhand/player.h"
#include "godhand/cOmbe.h"
#include "godhand/cCoreSave.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/vecInline.h"
#include "godhand/cVec.h"

#define PL_THROWN_KIND 0x3BE            /* CreateObj kind of the thrown object (cOmbe) */

/* v *= s, standing for the vector class's operator*=. Retail loads the factor in each arm and
 * multiplies once (0x281188..0x2811B8), then stores the rotation from $zero (0x28121C): one
 * multiply written after picking the factor keeps the normalize's 0.0f in a register for those
 * stores. So the multiply is in both arms, from one source line. The const reference is our
 * guess: with s by value it is 236 for 233 instructions. */
static __inline__ void vec_scale(cVec *v, const float &s)
{
    CVEC_MUL_SCALAR(*v, s);
}

/* Throw a cOmbe (kind 0x3BE, 0x280EE4) at the player; returns at once when CreateObj fails.
 * The target is the player's position 1.3 higher. When self has a child 0, the target also moves
 * by 0.4 across the line from child 0 to it: (-0.4, 0, 0) when `side` is set, else (0.4, 0, 0),
 * turned to that line's heading (0x280F78..0x281018). The start is child 5 (side set) or child 4
 * when that child exists, else (0, 1.3, 0.3) through self->mtx (0x28101C..0x2810C0). The speed is
 * the unit start-to-target vector (zero when they coincide) times 1.7 at game level 5, else 1.5
 * (0x281180..0x2811B8). arg1 is not read: a1 is overwritten at 0x280EBC. */
__attribute__((section(".text.func_00280EB8")))
void func_00280EB8(cGameObj *self, int arg1, int side)
{
    cVec pos;
    cVec speed;
    cVec off;
    cVec dst;
    cGameObj *obj;
    cOmBase *part;

    obj = CreateObj(PL_THROWN_KIND, 0xFFFF);
    if (obj == 0)
        return;
    cVec_zero(&pos);
    cVec_zero(&speed);
    cVec_zero(&off);
    cVec_zero(&dst);
    cVec_copy3(&dst, Getplayer()->pos);
    dst.y += 1.3f;
    speed.x = 0.0f; /* retail stores both and never reads them (0x280F4C, 0x280F50) */
    speed.y = 0.0f;
    {
        int frame[3]; /* cGameObj_childAt's dead store (0x280F54) */
        cOmBase *root = cGameObj_childAt(self, frame, 0);

        if (root != 0) {
            float mtx[16];
            CVEC_TEMPS;

            CVEC_INIT_SUB(ret_, &dst, root->pos);
            /* Copied with no self-check (0x280F9C..0x280FBC), so not operator=. */
            off.x = ret_.x;
            off.y = ret_.y;
            off.z = ret_.z;
            MtxInitRotY(mtx, capVu0Atan2(off.x, off.z));
            if (side)
                vec3_set(&off.x, -0.4f, 0.0f, 0.0f);
            else
                vec3_set(&off.x, 0.4f, 0.0f, 0.0f);
            cVec_applyMatrix(&off, mtx);
            CVEC_ADD_TO(dst, &off);
        }
    }
    pos.x = 0.0f;
    pos.y = 1.3f;
    pos.z = 0.3f;
    cVec_applyMatrix(&pos, self->mtx);
    {
        int frame[3]; /* the same slot (0x281064, 0x281084) */

        if (side)
            part = cGameObj_childAt(self, frame, 5);
        else
            part = cGameObj_childAt(self, frame, 4);
    }
    if (part != 0)
        cVec_copy3(&pos, part->pos);
    {
        CVEC_TEMPS;

        CVEC_SUB(&dst, &pos);
        /* Both copies have no self-check (0x2810E0..0x2810F4, 0x281164..0x281184). */
        off.x = ret_.x;
        off.y = ret_.y;
        off.z = ret_.z;
        cVec_unitOf(&tmp_, &off);
        CVEC_COPY(ret_, &tmp_); /* cVec_unitOf's result into the return slot */
        speed.x = ret_.x;
        speed.y = ret_.y;
        speed.z = ret_.z;
    }
    if (cCoreSave_getGameLevel(&D_00569B70) == 5)
        vec_scale(&speed, 1.7f);
    else
        vec_scale(&speed, 1.5f);
    /* (char *): the this adjustment is in bytes */
    cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta);
    cVec_copy3(obj->pos, &pos);
    cVec_copy3(&obj->posA, obj->pos);
    vec3_set(&obj->rot.x, 0.0f, 0.0f, 0.0f);
    /* (cOmbe *): CreateObj returns cGameObj *, and kind PL_THROWN_KIND is a cOmbe */
    cOmbe_SetSpeed((cOmbe *)obj, self, &speed, 0x1E);
}

}
