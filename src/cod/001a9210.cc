/* sn-2.95.3-136 matched TU. */

extern "C" {
#include "godhand/cModelFn.h"
#include "godhand/cModelSetup.h"
#include "godhand/cOm57.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"
}
/* SN C++: springMesh.h's helpers take const int &. */
/* Move to pos and rot, then rebuild the mesh's 3 columns by 5 rows: the even columns from the
 * world positions of the parts counted from the two D_00427948 names, the middle one halfway
 * between them, and set the springs up again. */
__attribute__((section(".text.func_001A9210")))
void func_001A9210(cOm57 *self, cVec *pos, cVec *rot)
{
    int i;
    int j;
    int n;
    int m;
    int row;
    int col;

    cVec_copy3(self->base.pos, pos);
    cVec_copy3(&self->base.rot, rot);
    /* cOm57 starts with cModel's fields (cOmBase) */
    cModel_calcNullPart((cModel *)self);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            /* j % 2 == 0: 57 words differ (of 221) */
            if (j == j / 2 * 2) {
                /* cOmBase_childAtIdx's dead store of the part count, at the bottom of the frame
                 * (0x1A92EC): int frame[3] is 37 words off (of 221). */
                int frame[4];
                cVec point;
                cOmBase *part = cOmBase_childAtIdx(&self->base, frame, D_00427948[j / 2] + i);

                /* (cParts *) twice: a child's record starts with cParts' fields */
                cParts_calcLocal((cParts *)part);
                func_001501D0((cParts *)part, self->base.objFlags);
                cVec_set4(&point, part->mtx[12], part->mtx[13], part->mtx[14], 1.0f);
                cVec_copy3(&SpringMesh_node(&self->mesh, j, i)->pos, &point);
            }
        }
    }
    /* Retail runs this loop with nothing in it (0x1A939C to 0x1A93D0). */
    for (n = 0; SpringMesh_isUnder(n, 5); n++) {
        for (m = 0; m < 3; m++) {
        }
    }
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 3; col++) {
            int base = SpringMesh_evenCol(col);

            /* col % 2 != 0: 21 words differ (of 221) */
            if (col != base) {
                /* with SpringMesh_modOf written twice instead of r: 10 words differ (of 221) */
                int r = SpringMesh_modOf(col, 2);
                cVec mid;
                cVec scaled;
                cVec diff;
                CVEC_TEMPS;
                /* (float): half a column per step from the even column */
                float t = (float)(col - base) * 0.5f;
                cVec *a = &SpringMesh_node(&self->mesh, col - r, row)->pos;
                cVec *b = &SpringMesh_node(&self->mesh, col + SpringMesh_modOf(2 - r, 2), row)->pos;
                cVec *d = &SpringMesh_node(&self->mesh, col, row)->pos;
                /* Bound before the subtraction: 2 words differ (of 221) without it. */
                cVec *df = &diff;

                /* *d = *a + (*b - *a) * t. Retail's one temporary here is the return slot (ret_,
                 * sp+0x30) and tmp_ goes unused; cVec.h's CVEC_SUB and CVEC_ADD work in tmp_, so
                 * the operators are written out (with the macros, 217 for 221 instructions). */
                /* without a_ and b_ (b and a passed to the macro), 16 words differ (of 221) */
                {
                    cVec *a_ = b;
                    cVec *b_ = a;
                    cVec *t_ = &ret_;

                    VU0_ZERO_VSUB_XYZ_MEM(&ret_, 0, a_, b_);
                    VU0_LQC2(4, t_, 0);
                    VU0_SQC2_MEM(4, &diff, 0);
                }
                VU0_LQC2(4, df, 0);
                VU0_SQC2_MEM(4, &ret_, 0);
                CVEC_MUL_SCALAR(ret_, t);
                VU0_LQC2(4, &ret_, 0);
                VU0_SQC2_MEM(4, &scaled, 0);
                VU0_LQC2(4, a, 0);
                VU0_SQC2_MEM(4, &ret_, 0);
                VU0_VADD_XYZ_IP(&ret_, 0, &scaled);
                VU0_LQC2(4, &ret_, 0);
                VU0_SQC2_MEM(4, &mid, 0);
                cVec_copy3(d, &mid);
            }
        }
    }
    func_002AD2B8(&self->mesh, 0x4C, D_00427958, 0xF, D_00427998, 0x26, 5.0f);
}

