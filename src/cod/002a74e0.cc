/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C with the macros of cVec.h, 497 instructions for 496. */
extern "C" {
#include "godhand/capVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cGame.h"
#include "godhand/cGameObj.h"
#include "godhand/cGameObjFn.h"
#include "godhand/gameWork.h"
#include "godhand/libm.h"
#include "godhand/lineGeom.h"
}
#include "godhand/cVecOps.h"
#include "godhand/fpu.h"

extern "C" {

/* The helpers in this file are our guess. */

static __inline__ PathLinePt *PathLineSet_ptAt(PathLineSet *set, int i)
{
    return &set->pts[i];
}

static __inline__ PathLine *PathLineSet_lineAt(PathLineSet *set, int i)
{
    return &set->lines[i];
}

/* The first point, or 0 when there is none. Without PathLineSet_ptAt, 495 for 496 instructions. */
static __inline__ PathLinePt *PathLineSet_pts(PathLineSet *set)
{
    if (set->ptNum <= 0) {
        return 0;
    }
    return PathLineSet_ptAt(set, 0);
}

/* The first line, or 0 when there is none. Without PathLineSet_lineAt, 4 words differ (of 496). */
static __inline__ PathLine *PathLineSet_lines(PathLineSet *set)
{
    if (set->lineNum <= 0) {
        return 0;
    }
    return PathLineSet_lineAt(set, 0);
}

/* PathLineSet_pts of the game's path. Retail reads the count through the game (lw 0x19C at
 * 0x2A777C) and the points through the path; with PathLineSet_pts, 495 for 496 instructions. */
static __inline__ PathLinePt *cGame_pts(cGame *game)
{
    PathLineSet *set = &game->path;

    if (game->path.ptNum <= 0) {
        return 0;
    }
    return PathLineSet_ptAt(set, 0);
}

/* func_00156BE8 for a point q that is a temporary: p moved towards q onto the line a-b. */
static __inline__ cVec footTowards(cVec &a, cVec &b, cVec &p, const cVec &q)
{
    return func_00156BE8(&a, &b, &p, &q);
}

static __inline__ int minInt(int a, int b)
{
    return a < b ? a : b;
}

/* Picks where self heads for on its way to goal and stores it in self->stored. storedWait is 0 for
 * a point on the way and 1 for the goal itself, but see the last case. Both ends are raised by
 * cGame.rate (0x2A7530, 0x2A75A4). The last argument isn't read. The search depth is 16 under 30
 * units and grows with the distance up to 64; it is half again as much with a height gap over 3.0,
 * then 5/4 of that when D_00747A50 is 0x300 and half when it is 0x700.
 * - Goal in sight or without a point near it: straight for it, its distance in unk510.
 * - A point near self: for the route's first point, or for its third or else its second when
 *   ChkLine finds the way clear. Straight for the goal when the route has no first point or that is
 *   the goal's. unk510 is the route's length.
 * - None near self: for the foot of self on the nearest line, whose number goes in pathLine, or for
 *   the route's first point, with storedWait 1, when the way to it is clear. unk510 is the length
 *   of the route from the line's point a; a is dropped when b comes next. With no line, or a line
 *   without both points, it stays at the goal and unk510 as it was. */
__attribute__((section(".text.func_002A74E0")))
void func_002A74E0(cGameObj *self, const cVec *goal, int unused)
{
    PathLineSet *path;
    cGame *game;
    PathLinePt *goalPt;
    PathLinePt *start;
    int goalNo;
    unsigned short startNo;
    int depth;
    float len;
    float gap;

    cVecOp to = *goal + cVecOp(0.0f, D_005CAC90.rate, 0.0f);
    cVec_copy3(&self->stored, &to);
    self->storedWait = 1;
    cVecOp from = *self->pos + cVecOp(0.0f, D_005CAC90.rate, 0.0f);
    {
        cVecOp d = from - to;

        len = sqrtf(capVu0LengthSq(&d));
    }
    if (len < 30.0f) {
        depth = 16;
    } else {
        /* A variable: retail loads the 64 before the multiplication (0x2A764C); with the number in
         * the call, 8 words differ (of 496). */
        int max = 64;

        /* (int): the depth is a whole number (cvt.w.s at 0x2A7654). */
        depth = minInt(16 + (int)((len - 30.0f) * 0.25f), max);
    }
    /* With __builtin_fabsf, 495 for 496 instructions. */
    FPU_ABS_S_TO(gap, goal->y - self->pos->y);
    if (gap > 3.0f) {
        depth = depth * 24 / 16;
    }
    if (D_00747A50 == 0x300) {
        depth = depth * 20 / 16;
    } else if (D_00747A50 == 0x700) {
        depth = depth / 2;
    }
    if (!ChkLine(&from, &to, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1)) {
        self->unk510 = len;
        self->storedWait = 1;
        return;
    }
    goalPt = func_002A7CD0(&to, 1);
    game = &D_005CAC90;
    path = &game->path;
    if (goalPt == 0) {
        self->unk510 = len;
        self->storedWait = 1;
        return;
    }
    start = func_002A7CD0(&from, 1);
    startNo = start ? start - cGame_pts(game) : PATHLINE_NO_POINT;
    if (start) {
        PathLinePt *first;

        /* Retail stores the distance (0x2A77C0) and then the route's length (0x2A7804). */
        cVec_copy3(&self->stored, &start->pos);
        self->unk510 = len;
        self->storedWait = 0;
        goalNo = goalPt - PathLineSet_pts(path);
        self->unk510 = func_0031BE88(path, self->route, 16, startNo, goalNo, depth);
        first = PathLineSet_point(path, self->route[0]);
        if (!first || self->route[0] == goalNo) {
            cVec_copy3(&self->stored, &to);
            self->storedWait = 1;
            return;
        }
        cVec_copy3(&self->stored, &first->pos);
        self->storedWait = 0;
        /* Retail tests route[0] again here and below (0x2A7888, 0x2A7920). */
        if (self->route[0] != goalNo && self->route[1] != goalNo
            && self->route[2] != PATHLINE_NO_POINT) {
            PathLinePt *pt = PathLineSet_point(path, self->route[2]);

            if (pt && !ChkLine(&from, &pt->pos, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1)) {
                cVec_copy3(&self->stored, &pt->pos);
                self->storedWait = 0;
                return;
            }
        }
        if (self->route[0] != goalNo && self->route[1] != PATHLINE_NO_POINT) {
            PathLinePt *pt = PathLineSet_point(path, self->route[1]);

            if (pt && !ChkLine(&from, &pt->pos, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1)) {
                cVec_copy3(&self->stored, &pt->pos);
                self->storedWait = 0;
            }
        }
    } else {
        PathLine *line = PathLine_findNearest(&from, 1);
        PathLinePt *a;
        PathLinePt *b;

        if (!line) {
            return;
        }
        self->pathLine = line - PathLineSet_lines(path);
        a = PathLineSet_point(path, line->a);
        b = PathLineSet_point(path, line->b);
        if (!a || !b) {
            return;
        }
        self->unk510 = func_0031BE88(path, self->route, 16, line->a,
                                     goalPt - PathLineSet_pts(path), depth);
        if (self->route[1] == line->b) {
            /* Copied in blocks (0x2A7AD4 to 0x2A7B48); a loop gives 478 for 496 instructions. */
            __builtin_memcpy(&self->route[0], &self->route[1], 15 * sizeof(int));
        }
        cVec across = Triangle_edgePerp(&a->pos, &b->pos, &from);
        cVec foot = footTowards(a->pos, b->pos, from, from + across);
        cVec_copy3(&self->stored, &foot);
        self->storedWait = 0;
        if (self->route[0] != PATHLINE_NO_POINT) {
            PathLinePt *pt = PathLineSet_point(path, self->route[0]);

            if (pt && !ChkLine(&from, &pt->pos, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1)) {
                cVec_copy3(&self->stored, &pt->pos);
                self->storedWait = 1;
            }
        }
    }
}

}
