/* sn-2.95.3-136 matched TU. */
#include "godhand/capVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cGame.h"
#include "godhand/cGameObj.h"
#include "godhand/cGameObjSort.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"

/* The helpers in this file are our guess. */

/* The number of points. Retail reads it again for the range check (0x2A7D58, 0x2A7D78); with
 * set->ptNum in the loop's test 57 words differ (of 217). */
static __inline__ int PathLineSet_ptNum(PathLineSet *set)
{
    return set->ptNum;
}

/* The point of an entry. (PathLinePt *): the sort's entry type holds it as an int. */
static __inline__ PathLinePt *near_pt(const cGameObjSortEnt *e)
{
    return (PathLinePt *)e->id;
}

/* How often n can be halved before it is 1 (0x2A7E78). */
static __inline__ int near_log2(int n)
{
    int k = 0;

    while (n != 1) {
        n >>= 1;
        k++;
    }
    return k;
}

/* The STL's __value_type: a null pointer that only carries the entry type. It takes the iterator by
 * reference, here its address. */
static __inline__ cGameObjSortEnt *near_valueType(cGameObjSortEnt *const *it)
{
    return 0;
}

/* std::sort over [first, last). Retail has a copy of first in $a0 before the loop that counts the
 * depth (0x2A7E60), as when first's address is taken; with 0 for near_valueType, 23 words differ
 * (of 217). */
static __inline__ void near_sort(cGameObjSortEnt *first, cGameObjSortEnt *last)
{
    if (first != last) {
        func_002A8EF0(first, last, near_valueType(&first), near_log2(last - first) * 2, 0);
        cGameObjSortEnt_finalInsertionSort(first, last, 0);
    }
}

/* Drop the points from..to-1 that ChkLine finds blocked from pos. */
static __inline__ void near_dropBlocked(cGameObjSortEnt *near, cVec *pos, int from, int to)
{
    int i;

    for (i = from; i < to; i++) {
        if (near_pt(&near[i]) != 0
            && ChkLine(pos, near_pt(&near[i]), 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1))
            near[i].id = 0;
    }
}

/* Drop the four farther points. */
static __inline__ void near_clearFar(cGameObjSortEnt *near)
{
    int i;

    for (i = 4; i < 8; i++)
        near[i].id = 0;
}

/* 1 when one of the four nearer points is left. */
static __inline__ int near_any(cGameObjSortEnt *near)
{
    int found = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (near_pt(&near[i]) != 0)
            found = 1;
    }
    return found;
}

/* The first point left, or 0. */
static __inline__ PathLinePt *near_first(cGameObjSortEnt *near)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (near_pt(&near[i]) != 0)
            return near_pt(&near[i]);
    }
    return 0;
}

/* The point of the stage path nearest to pos among those less than 600 units from it and less than
 * 1 above or below it, or 0. Keeps the eight nearest in order. When check is set, those of the
 * first four that ChkLine finds blocked are dropped. If one of the four is left the other four are
 * dropped, else the other four are tested, whatever check is (0x2A7F48). Returns the first one
 * left. */
__attribute__((section(".text.func_002A7CD0")))
PathLinePt *func_002A7CD0(cVec *pos, int check)
{
    cGameObjSortEnt near[8];
    CVEC_TEMPS;
    /* Retail forms D_005CAC90, then adds 0x18C (0x2A7CD8, 0x2A7CF4). With &D_005CAC90.path: 215
     * for 217 instructions. */
    cGame *game = &D_005CAC90;
    PathLineSet *set = &game->path;
    int far = 0;
    int i;
    int j;
    int k;

    for (k = 0; k < 8; k++) {
        near[k].id = 0;
        near[k].key = 360000.0f;
    }
    for (i = 0; i < PathLineSet_ptNum(set); i++) {
        PathLinePt *pt = PathLineSet_point(set, i);
        float d;
        float dy;

        CVEC_SUB(&pt->pos, pos);
        d = capVu0LengthSq(&ret_);
        /* The absolute value is taken before the distances are compared (0x2A7DD0). With
         * __builtin_fabsf: 11 words differ (of 217). */
        FPU_ABS_S_TO(dy, pt->pos.y - pos->y);
        if (d < near[far].key && dy < 1.0f) {
            near[far].id = (int)pt; /* (int): as in near_pt */
            near[far].key = d;
            far = 0;
            for (j = 1; j < 8; j++) {
                if (near[far].key < near[j].key)
                    far = j;
            }
        }
    }
    near_sort(near, near + 8);
    if (check)
        near_dropBlocked(near, pos, 0, 4);
    if (!near_any(near))
        near_dropBlocked(near, pos, 4, 8);
    else
        near_clearFar(near);
    return near_first(near);
}
