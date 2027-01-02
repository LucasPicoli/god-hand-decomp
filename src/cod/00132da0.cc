/* sn-2.95.3-136 matched TU. */
/* C++ for the vectors declared after the early return and cVecOps.h's operators (our guess): their
 * temporaries share stack slots 0x90 and 0xA0 between the two blocks (0x132EB8, 0x133010). The same
 * steps in plain C give each temporary its own slot, 265 instructions for 261. */
extern "C" {
#include "godhand/bitWord.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/sceVu0.h"
}
#include "godhand/cVecOps.h"

extern "C" {

/* The wall test of obj's move from posA to pos, both raised 0.8. 0 when obj's screen collision is
 * off (0x132E08). The line between them is made half the radius longer at each end (0x132F84,
 * 0x132FB8); where it hits a wall, the point tested is half the radius back from the hit towards
 * the start (0x133010 to 0x133110), else it is pos raised 0.8. Returns whether
 * cCollisionScroll_searchBall finds a wall within radius of that point. */
__attribute__((section(".text.ChkCollScrWall")))
int ChkCollScrWall(cGameObj *obj, float radius, cVec *hit, unsigned int exclude,
                   struct AK_HIT_INFO **info, unsigned int room, unsigned int *count)
{
    if (TestBit(&obj->scrFlags, GAMEOBJ_SCR_NOSCRCOLL_BIT)) {
        return 0;
    }

    cVecOp from;
    cVecOp to;
    cVecOp dir;
    cVecOp unit;
    cVecOp wall;
    cVecOp pos;
    float up = 0.8f;    /* set before the copies (0x132E2C); written in place, 14 words differ */

    cVec_copy3(&from, &obj->posA);
    from.y += up;
    cVec_copy3(&to, obj->pos);
    to.y += up;
    {
        CVEC_TEMPS;

        /* retail forms tmp_'s address, then ret_'s, before the difference (0x132E90, 0x132E94);
         * with operator- here and below, 2 words differ (of 261) */
        CVEC_SET_SUB_BOUND_VIA_T(dir, &to, &from);
    }
    unit = cVec_unit(dir);

    float half = radius * 0.5f;

    {
        /* in a block of its own: the next product uses the same slot (0x132F80, 0x132FB4) */
        cVecOp ext = unit * half;

        VU0_VSUB_XYZ_IP(&from, 0, &ext);
    }
    to += unit * half;
    if (ChkLine(&from, &to, &wall, 0, 1, exclude, 0, 0, 0, 0, 0, 0, 1) != 0) {
        cVecOp back;

        {
            CVEC_TEMPS;

            CVEC_SET_SUB_BOUND_VIA_T(back, &from, &wall);
        }
        back = cVec_unit(back);
        sceVu0ScaleVector(&back, &back, half);
        pos = wall + back;
    } else {
        cVec_copy3(&pos, obj->pos);
        pos.y += up;
    }
    return cCollisionScroll_searchBall(&D_005CAE50, obj, &pos, radius, hit, 1, exclude, info,
                                       room, count) != 0;
}

}
