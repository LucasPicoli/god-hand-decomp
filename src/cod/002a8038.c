/* sn-2.95.3-136 matched TU. */
#include "godhand/cGame.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/lineGeom.h"
#include "godhand/newlibString.h"
#include "godhand/vu0.h"

/* Line i of the set, or 0 when i is outside 0..lineNum. The helper is our guess. */
static __inline__ PathLine *PathLineSet_line(PathLineSet *set, int i)
{
    long in = 0;

    if (i >= 0) {
        int below = i < set->lineNum;

        in = below;
    }
    if ((in & 0xFF) == 0) {
        return 0;
    }
    return &set->lines[i];
}

/* Point i of the set, or 0 when i is outside 0..ptNum. The helper is our guess.
 * i > -1: retail tests the index with slti (0x2A811C). With i >= 0: 277 for 283. */
static __inline__ PathLinePt *PathLineSet_point(PathLineSet *set, int i)
{
    long in = 0;

    if (i > -1) {
        int below = i < set->ptNum;

        in = below;
    }
    if ((in & 0xFF) == 0) {
        return 0;
    }
    return &set->pts[i];
}

/* Nearest path line to pos. Keeps the four nearest, and when check is set drops
 * any ChkLine finds blocked. Returns the nearest one left, or 0. */
__attribute__((section(".text.func_002A8038")))
PathLine *func_002A8038(cVec *pos, int check)
{
    float dist[4];
    PathLine *near[4];
    cVec foot;
    cVec ret;
    cVec dir;
    cVec sum;
    LenPosLineReslt where;
    LenPosLineReslt end;
    /* Retail forms D_005CAC90, then adds 0x18C (0x2A8044, 0x2A804C).
     * With &D_005CAC90.path: 281 for 283 instructions. */
    cGame *game = &D_005CAC90;
    PathLineSet *set = &game->path;
    int far = 0;
    int i;
    int j;
    /* Retail keeps 0x40000000 in $s5 (0x2A80C8). With the constant in the test: 281 for 283. */
    int mask;
    cVec *sump;

    __builtin_memcpy(dist, D_0044AE10, sizeof(dist));
    func_003A52F0(near, 0, sizeof(near));
    /* The bound is tested at the bottom and lineNum is reloaded (0x2A8208).
     * With for (i = 0; i < set->lineNum; i++): 281 for 283 instructions. */
    for (i = 0; ; i++) {
        PathLine *ln;
        float d;

        if (i >= set->lineNum) {
            break;
        }
        ln = PathLineSet_line(set, i);

        mask = 0x40000000;
        if (!(ln->flags & mask) && ln->flags < 0) {
            continue;
        }
        d = LengthPositionToGivenLine(pos, &PathLineSet_point(set, ln->a)->pos,
                                      &PathLineSet_point(set, ln->b)->pos, &where);
        if (d < dist[far]) {
            dist[far] = d;
            near[far] = ln;
            far = 0;
            for (j = 1; j < 4; j++) {
                if (dist[far] < dist[j]) {
                    far = j;
                }
            }
        }
    }
    if (check != 0) {
        for (i = 0; i < 4; i++) {
            PathLinePt *a;
            PathLinePt *b;

            if (near[i] == 0) {
                continue;
            }
            a = PathLineSet_point(set, near[i]->a);
            b = PathLineSet_point(set, near[i]->b);
            LengthPositionToGivenLine(pos, &a->pos, &b->pos, &end);
            if (end == LENPOS_NEAR_A) {
                if (ChkLine(pos, a, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1) == 0) {
                    continue;
                }
            } else if (end == LENPOS_NEAR_B) {
                if (ChkLine(pos, b, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1) == 0) {
                    continue;
                }
            } else {
                Triangle_edgePerp(&foot, &a->pos, &b->pos, pos);
                /* Retail stores &sum at 0x2A8238 and reloads it at 0x2A8384.
                 * Without the pointer: 281 for 283. Set before the loop: 8 words differ. */
                sump = &sum;
                VU0_LQC2(4, pos, 0);
                VU0_SQC2_MEM(4, &sum, 0);
                VU0_VADD_XYZ_IP(&sum, 0, &foot);
                VU0_LQC2(4, sump, 0);
                VU0_SQC2_MEM(4, &dir, 0);
                func_00156BE8(&ret, &a->pos, &b->pos, pos, &dir);
                foot.x = ret.x;
                foot.y = ret.y;
                foot.z = ret.z;
                if (ChkLine(pos, &foot, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1) == 0) {
                    continue;
                }
            }
            near[i] = 0;
            dist[i] = D_0044AE20;
        }
    }
    far = 0;
    for (j = 1; j < 4; j++) {
        if (dist[j] < dist[far]) {
            far = j;
        }
    }
    return near[far];
}
