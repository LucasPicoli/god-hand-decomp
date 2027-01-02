/* sn-2.95.3-136 matched TU. */
/* C++: the vectors and matrices of the separate blocks share stack space (pos is at 0xC0 in both
 * of the camera-facing arms, 0x2FE16C and 0x2FE1D4). As plain C, "496 for 498 instructions". */
extern "C" {

#include "godhand/espSprite.h"
#include "godhand/cFxTrail.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/cNode.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cVec.h"
#include "godhand/gsPacket.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

#define QUAD_SPIN 0x200       /* the quad turns with the node's rotation on the screen (0x2FE364) */

/* v measured from the other side. The helper is our guess: retail reads the flags again after the
 * size is stored (0x2FE360), so the pivot's address is taken. With px = 1.0f - px in place, "496
 * for 498 instructions". */
static inline void mirror(float &v)
{
    v = 1.0f - v;
}

/* a / b. The helper is our guess: retail gives the 1.0 a register of its own for the loop (mov.s
 * at 0x2FE6CC, used at 0x2FE73C). With 1.0f / screen.w in place, "497 for 498 instructions". */
static inline float ratio(float a, float b)
{
    return a / b;
}

/* Projects the four corners of the node's quad into vtx, as GS 12.4 with z times 16, and their Q
 * into D_0061B7A8. Returns the sort depth; func_002FE0D8 passes on a non-zero result of the clip
 * test of the origin, and returns -1 when a corner is behind the camera or outside the drawing area
 * or when all four are off one side of the screen. */
__attribute__((section(".text.func_002FE0D8")))
int func_002FE0D8(EspAnim *self, EspQuadVtx *vtx)
{
    float mtx[16];
    int depth;
    float zofs;
    float px, py;

    MtxCopy(mtx, D_005CAFF0[0]->mtx[4]);
    if (quadFlag(self, QUAD_FACE_CAMERA) && quadFlag(self, QUAD_FACE_YAW)
        && quadFlag(self, QUAD_FACE_PITCH)) {
        float local[16];
        float view[16];

        MtxCopy(view, D_005CAFF0[0]->mtx[5]);
        cVec pos = StoreVecFromFieldB0_2B6160(self);
        sceVu0ApplyMatrix(&pos, view, &pos);
        MtxCopy(local, func_002B6328(self));
        CopyVec3ToField30_147C40(local, &pos);
        MtxMultiply(mtx, mtx, local);
    } else if (self->u.flags & QUAD_FACE_YAW) {
        float local[16];
        float base[16];
        float view[16];

        MtxCopy(view, D_005CAFF0[0]->mtx[5]);
        cVec pos = StoreVecFromFieldB0_2B6160(self);
        sceVu0ApplyMatrix(&pos, view, &pos);
        MtxCopy(base, func_002B6328(self));
        cVec rot;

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

    zofs = 0.0f;
    if (self->lift != 0.0f) {
        cVec pos = StoreVecFromFieldB0_2B6160(self);
        int clipped = func_002FDE60(mtx, &pos, self->lift, &depth, &zofs);

        if (clipped)
            return clipped;
    } else {
        int clipped = func_002FDDA8(mtx, &depth);

        if (clipped)
            return clipped;
    }

    px = self->pivotX;
    py = self->pivotY;
    if (self->u.flags & FXTRAIL_FLIP_A)
        mirror(px);
    if (self->u.flags & FXTRAIL_FLIP_B)
        mirror(py);

    {
        cVec size;

        cVec_set4(&size, self->width, 1.0f, 0.0f, 1.0f);
        if (self->u.flags & QUAD_SPIN) {
            cVec scl;
            float turn[16];
            cVec rot;

            D_0061B710.x = 0.0f;
            D_0061B710.y = 0.0f;
            D_0061B710.z = 0.0f;
            D_0061B710.w = 1.0f;
            sceVu0ApplyMatrix(&D_0061B700, mtx, &D_0061B710);
            D_0061B7A8[0].f = D_0061B7A8[1].f = D_0061B7A8[2].f = D_0061B7A8[3].f
                = 1.0f / D_0061B700.w;
            sceVu0DivVector(&D_0061B700, &D_0061B700, D_0061B700.w);
            CopyVec16From20_B62E0(&scl, &self->base);
            D_0061B720[0].x = -(scl.x * px);
            D_0061B720[0].y = -(scl.y * py);
            D_0061B720[0].z = 0.0f;
            D_0061B720[0].w = 1.0f;
            D_0061B720[1].x = -(-scl.x * (1.0f - px));
            D_0061B720[1].y = -(scl.y * py);
            D_0061B720[1].z = 0.0f;
            D_0061B720[1].w = 1.0f;
            D_0061B720[2].x = -(scl.x * px);
            D_0061B720[2].y = -(-scl.y * (1.0f - py));
            D_0061B720[2].z = 0.0f;
            D_0061B720[2].w = 1.0f;
            D_0061B720[3].x = -(-scl.x * (1.0f - px));
            D_0061B720[3].y = -(-scl.y * (1.0f - py));
            D_0061B720[3].z = 0.0f;
            D_0061B720[3].w = 1.0f;
            func_002B62F8(&rot, &self->base);
            MtxInitRotVec(turn, &rot, 0);
            sceVu0ApplyMatrix(&D_0061B720[0], turn, &D_0061B720[0]);
            sceVu0ApplyMatrix(&D_0061B720[1], turn, &D_0061B720[1]);
            sceVu0ApplyMatrix(&D_0061B720[2], turn, &D_0061B720[2]);
            sceVu0ApplyMatrix(&D_0061B720[3], turn, &D_0061B720[3]);
            sceVu0AddVector(&D_0061B720[0], &D_0061B720[0], &D_0061B700);
            sceVu0AddVector(&D_0061B720[1], &D_0061B720[1], &D_0061B700);
            sceVu0AddVector(&D_0061B720[2], &D_0061B720[2], &D_0061B700);
            sceVu0AddVector(&D_0061B720[3], &D_0061B720[3], &D_0061B700);
            sceVu0FTOI4Vector(&vtx[0], &D_0061B720[0]);
            sceVu0FTOI4Vector(&vtx[1], &D_0061B720[1]);
            sceVu0FTOI4Vector(&vtx[2], &D_0061B720[2]);
            sceVu0FTOI4Vector(&vtx[3], &D_0061B720[3]);
            if (self->lift != 0.0f) {
                /* (int): the vertices are in whole GS units */
                vtx[0].z += (int)zofs;     /* as above */
                vtx[1].z += (int)zofs;     /* as above */
                vtx[2].z += (int)zofs;     /* as above */
                vtx[3].z += (int)zofs;     /* as above */
            }
            {
                int i;
                /* GS 12.4 bounds of the screen */
                /* windowLeft, windowRight: with the width by value, 17 words differ (of 498) */
                int xmin = windowLeft(&D_003C1180) << 4;
                int xmax = windowRight(&D_003C1180) << 4;
                int ymin = D_00586B80 << 4;
                int ymax = (D_00586B80 + D_003C118C) << 4;
                int left = 0, right = 0, top = 0, bottom = 0;

                for (i = 0; i < 4; i++) {
                    int x, y;

                    if (vtx[i].z < 0)
                        return -1;
                    x = vtx[i].x;
                    y = vtx[i].y;
                    /* (unsigned int): one test for both ends of the range */
                    if ((unsigned int)(x - 0xA0) > 0xFEC0)
                        return -1;
                    if ((unsigned int)(y - 0xA0) > 0xFEC0)    /* as above */
                        return -1;
                    left += x < xmin;
                    right += xmax < x;
                    top += y < ymin;
                    bottom += ymax < y;
                }
                if (left == 4 || right == 4 || top == 4 || bottom == 4)
                    return -1;
            }
        } else {
            cVec corner[4];
            int i;
            float none;
            EspQ *q = D_0061B7A8;
            EspQuadVtx *v = vtx;
            int left = 0, right = 0, top = 0, bottom = 0;

            corner[0].x = size.x * px;
            corner[0].y = size.y * py;
            corner[0].z = 0.0f;
            corner[0].w = 1.0f;
            corner[1].x = -size.x * (1.0f - px);
            corner[1].y = size.y * py;
            corner[1].z = 0.0f;
            corner[1].w = 1.0f;
            corner[2].x = size.x * px;
            corner[2].y = -size.y * (1.0f - py);
            corner[2].z = 0.0f;
            corner[2].w = 1.0f;
            corner[3].x = -size.x * (1.0f - px);
            corner[3].y = -size.y * (1.0f - py);
            corner[3].z = 0.0f;
            corner[3].w = 1.0f;
            /* A local for the 0 is our guess: retail loads it before the loop (0x2FE6AC) and tests
             * it at 0x2FE75C. With 0.0f in the test, 497 for 498 instructions. */
            none = 0.0f;
            for (i = 0; i < 4; i++) {
                cVec screen;
                int x, y;

                sceVu0ApplyMatrix(&screen, mtx, &corner[i]);
                q->f = ratio(1.0f, screen.w);
                sceVu0ScaleVector(&screen, &screen, q->f);
                sceVu0FTOI4Vector(v, &screen);
                if (self->lift != none)
                    v->z += (int)zofs;      /* (int): whole GS units */
                if (v->z < 0)
                    return -1;
                x = v->x;
                y = v->y;
                /* (unsigned int): one test for both ends of the range */
                if ((unsigned int)(x - 0xA0) > 0xFEC0)
                    return -1;
                if ((unsigned int)(y - 0xA0) > 0xFEC0)    /* as above */
                    return -1;
                left += x < windowLeft(&D_003C1180) << 4;
                right += windowRight(&D_003C1180) << 4 < x;
                top += y < D_00586B80 << 4;
                bottom += (D_00586B80 + D_003C118C) << 4 < y;
                v++;
                q++;
            }
            if (left == 4 || right == 4 || top == 4 || bottom == 4)
                return -1;
        }
    }
    return depth;
}

}
