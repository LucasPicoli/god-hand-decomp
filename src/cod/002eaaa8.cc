/* sn-2.95.3-136 matched TU. */
/* C++: in C the vectors and matrices of the separate blocks share no stack space: a frame of 0x2F0
 * bytes for 0x1D0, and 304 for 306 instructions. */

extern "C" {

#include "godhand/espSprite.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/cNode.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cVec.h"
#include "godhand/gsPacket.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

/* Bits of the node's flags read here. The names are ours. */
#define QUAD_WORLD         0x01000000   /* placed in the world; else on the screen */
#define QUAD_FACE_CAMERA   0x80000000   /* with the next two: turned to the camera both ways */
#define QUAD_FACE_YAW      0x40000000   /* alone: turned to it, but stays upright */
#define QUAD_FACE_PITCH    0x20000000
#define QUAD_FLIP_X        0x10000000
#define QUAD_FLIP_Y        0x08000000

#define QUAD_HEIGHT        10.0f
#define QUAD_MARGIN        0x400        /* how far off the screen a point may be */

/* One flag bit. Retail tests the three face bits one at a time (0x2EABBC, 0x2EABC4, 0x2EABD0).
 * The helper is our guess; with the tests written out, 300 for 306 instructions. */
static inline unsigned int quadFlag(const EspSprtNode *node, unsigned int bit)
{
    return node->anim.u.flags & bit;
}

/* Project the point (sx, sy) of the node's quad into vtx and write its Q. Returns 0 when it is
 * behind the camera or more than QUAD_MARGIN off the screen. */
__attribute__((section(".text.func_002EAAA8")))
int func_002EAAA8(EspSprtNode *self, float sx, float sy, EspQuadVtx *vtx, float *q)
{
    int x, y;
    float mtx[16];
    int depth = 0;
    float zOfs = 0.0f;
    float px, py;

    if ((self->anim.u.flags & QUAD_WORLD) == 0) {
        MtxCopy(mtx, CallThenReturnPlusB0_002B6420_2B61B0(self));
        mtx[0] *= -0.1f;
        mtx[5] *= -0.1f;
        /* (float): the window centre is an int converted to float (cvt.s.w 0x2EAB64). */
        mtx[12] += (float)(GS_WINDOW_CENTER - D_003C1180 / 2);
        /* (float): D_00586B80 is an int converted to float (cvt.s.w 0x2EAB28). */
        mtx[13] += (float)D_00586B80;
        mtx[14] = 65535.0f;
    } else {
        int hidden;

        MtxCopy(mtx, D_005CAFF0[0]->mtx[4]);
        if (quadFlag(self, QUAD_FACE_CAMERA) && quadFlag(self, QUAD_FACE_YAW)
            && quadFlag(self, QUAD_FACE_PITCH)) {
            float local[16];
            float view[16];
            cVec pos;

            MtxCopy(view, D_005CAFF0[0]->mtx[5]);
            StoreVecFromFieldB0_2B6160(&pos, self);
            sceVu0ApplyMatrix(&pos, view, &pos);
            MtxCopy(local, func_002B6328(self));
            CopyVec3ToField30_147C40(local, &pos);
            MtxMultiply(mtx, mtx, local);
        } else if (self->anim.u.flags & QUAD_FACE_YAW) {
            float local[16];
            float base[16];
            cVec pos;
            float view[16];
            cVec rot;

            MtxCopy(view, D_005CAFF0[0]->mtx[5]);
            StoreVecFromFieldB0_2B6160(&pos, self);
            sceVu0ApplyMatrix(&pos, view, &pos);
            MtxCopy(base, func_002B6328(self));
            CVEC_COPY(rot, &D_005CAFF0[0]->rot);
            rot.y = 0.0f;
            MtxMulRotVec(local, base, &rot, 4);
            CopyVec3ToField30_147C40(local, &pos);
            MtxMultiply(mtx, mtx, local);
        } else {
            float local[16];
            float view[16];

            MtxCopy(local, CallThenReturnPlusB0_002B6420_2B61B0(self));
            MtxCopy(view, D_005CAFF0[0]->mtx[0]);
            MtxMultiply(mtx, view, local);
        }
        if (self->unk254 != 0.0f) {
            cVec pos;

            StoreVecFromFieldB0_2B6160(&pos, self);
            hidden = func_002FDE60(mtx, &pos, self->unk254, &depth, &zOfs);
        } else {
            hidden = func_002FDDA8(mtx, &depth);
        }
        if (hidden) {
            return 0;
        }
    }

    px = self->anim.pivotX;
    py = self->anim.pivotY;
    if (self->anim.u.flags & QUAD_FLIP_X) {
        px = 1.0f - px;
    }
    if (self->anim.u.flags & QUAD_FLIP_Y) {
        py = 1.0f - py;
    }

    {
        cVec size;
        cVec point;
        cVec screen;

        cVec_set4(&size, self->anim.width * QUAD_HEIGHT, QUAD_HEIGHT, 0.0f, 1.0f);
        point.w = 1.0f;
        point.z = 0.0f;
        point.x = size.x * px + (-size.x * (1.0f - px) - size.x * px) * sx;
        point.y = size.y * py + (-size.y * (1.0f - py) - size.y * py) * sy;
        sceVu0ApplyMatrix(&screen, mtx, &point);
        *q = 1.0f / screen.w;
        sceVu0ScaleVector(&screen, &screen, *q);
        sceVu0FTOI4Vector(vtx, &screen);
    }

    if (self->unk254 != 0.0f) {
        /* (int): retail converts zOfs to an int and adds it to z (cvt.w.s 0x2EAE9C). */
        vtx->z += (int)zOfs;
    }
    if (vtx->z < 0) {
        return 0;
    }
    x = vtx->x >> 4;
    y = vtx->y >> 4;
    if (x < GS_WINDOW_CENTER - D_003C1180 / 2 - QUAD_MARGIN) {
        return 0;
    }
    if (GS_WINDOW_CENTER - D_003C1180 / 2 + D_003C1180 + QUAD_MARGIN < x) {
        return 0;
    }
    if (y < D_00586B80 - QUAD_MARGIN || D_00586B80 + D_003C118C + QUAD_MARGIN < y) {
        return 0;
    }
    return 1;
}

}
