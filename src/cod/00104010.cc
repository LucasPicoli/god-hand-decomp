/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, the function is 2145 for 2175 instructions. C++ gives the range test
 * its const int & parameters (slt at 0x1042C0, then andi 0xFF at 0x1042C8). */
extern "C" {

#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/vecInline.h"
#include "godhand/capVu0.h"
#include "godhand/cloth.h"
#include "godhand/fpu.h"
#include "godhand/pl00.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/newlibStdlib.h"
#include "godhand/mtx.h"

extern float D_003BD880[];              /* (0, 0, 0, 1) */
extern float D_003BC7C8;                /* the most windSin steps by, 1.2 */
extern const char D_0041B7E8[];         /* "pl00" */

/* Child number idx of b, or 0 when idx is out of range; *frame gets the child count.
 * cOmBase_childAtIdx, whose range test is by value, gives 2148 for 2175 instructions. */
static __inline__ cOmBase *childAtRange(cObj *b, int *frame, int idx)
{
    int n = b->partNum;

    *frame = n;
    if (cOmBase_inRange(idx, 0, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* The part of joint no: from cloth's own table when it has one, else self's child. no is a
 * reference, so the joint number is read again in each arm (0x1049D4, 0x1049F4); by value, 2156
 * for 2175 instructions. */
static __inline__ cOmBase *partAt(cObj *self, CLOTH_INFO *cloth, int *frame,
                                  const unsigned char &no)
{
    if (cloth->pPtbl != 0) {
        return cloth->pPtbl[no];
    }
    return childAtRange(self, frame, no);
}

/* p = the part of joint no, for a number already in a local. As a call to partAt, 2206 for 2175
 * instructions. */
#define PART_AT(p, no)                                          \
    if (cloth->pPtbl != 0) {                                    \
        p = cloth->pPtbl[no];                                   \
    } else {                                                    \
        p = childAtRange(self, &f.count, no);                   \
    }

/* *ret = *a - *b; operator-, with its temporary. */
static __inline__ void subTo(cVec *ret, const cVec *a, const cVec *b)
{
    cVec tmp;

    VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, a, b);
    VU0_LQC2_SQC2_MEM(4, ret, &tmp);
}

/* *ret = *a * s; operator*, with its temporary. */
static __inline__ void mulTo(cVec *ret, const cVec *a, float s)
{
    cVec tmp;

    VU0_LQC2_SQC2_MEM(4, &tmp, a);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
    VU0_LQC2_SQC2_MEM(4, ret, &tmp);
}

/* *a += *b; operator+=. An inline because of the wind: CVEC_ADD_TO there, 189 words differ (of
 * 2175). */
static __inline__ void addTo(cVec *a, const cVec *b)
{
    VU0_VADD_XYZ_IP(a, 0, b);
}

/* *d = the direction of p's link at rest. For d in the last loop, cVec_copy3 on its own gives 2173
 * for 2175 instructions: one more inline level keeps &d in a stack slot (0x105C54). */
static __inline__ void copyNormal(cVec *d, const PEN_INFO *p)
{
    cVec_copy3(d, &p->normal);
}

/* v = v scaled to length 1. */
#define NORMALIZE(v)                                            \
    {                                                           \
        cVec tmp;                                               \
                                                                \
        cVec_unitOf(&tmp, &(v));                                \
        VU0_LQC2_SQC2_MEM(4, &f.ret, &tmp);                     \
        cVec_copy3(&(v), &f.ret);                               \
    }

#define IS_ZERO(v) ((v).x == 0.0f && (v).y == 0.0f && (v).z == 0.0f)

/* A fixed joint goes back to where it stays. */
#define KEEP_FIXED(p)                                           \
    if ((p)->flag & 1) {                                        \
        cVec_copy3(&(p)->pos, &(p)->fixPos);                    \
    }

/* Raise w to floorOfs above the floor. If that leaves it right above or below q, move it aside
 * at random. */
#define KEEP_ABOVE(q)                                           \
    float y = floor + w->floorOfs * scale;                      \
                                                                \
    if (w->pos.y < y) {                                         \
        w->pos.y = y;                                           \
        if ((q) != 0 && w->pos.x == (q)->pos.x && w->pos.z == (q)->pos.z) { \
            w->pos.x += fRand1_1();                             \
            w->pos.z += fRand1_1();                             \
        }                                                       \
    }

/* wind = src times the sine of the wind's phase at the joint, plus 1, and times the joint's rate,
 * for the tables the cloth has; then w's position += wind. Without pWindSin the whole factor is 0,
 * so there is no wind (0x104534, 0x104630). rates is a local: read from cloth each time, 2177 for
 * 2175 instructions. */
#define BLOW(src)                                               \
    {                                                           \
        float *rates;                                           \
                                                                \
        ang = 0.0f;                                             \
        if (cloth->pWindSin != 0) {                             \
            ang = capVu0Sin(Adjust_theta(cloth->windSin + cloth->pWindSin[i])) + 1.0f; \
            mulTo(&f.ret, src, ang);                            \
            cVec_copy3(&wind, &f.ret);                          \
        }                                                       \
        rates = cloth->pWindRate;                               \
        if (rates != 0) {                                       \
            mulTo(&f.ret, src, ang);                            \
            cVec_copy3(&wind, &f.ret);                          \
            CVEC_MUL_SCALAR(wind, rates[i]);                    \
        }                                                       \
        addTo(&w->pos, &wind);                                  \
    }

/* d = q's position - w's, and len its length. The subtraction is open-coded: as subTo, 6 words
 * differ (of 2175). FPU_SQRT_S: __builtin_sqrtf gives 2195 for 2175 instructions. */
#define LINK_TO(q)                                              \
    {                                                           \
        cVec tmp;                                               \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &(q)->pos, &w->pos);     \
        VU0_LQC2_SQC2_MEM(4, &f.ret, &tmp);                     \
    }                                                           \
    cVec_copy3(&d, &f.ret);                                     \
    {                                                           \
        float sq = d.x * d.x + d.y * d.y + d.z * d.z;           \
                                                                \
        FPU_SQRT_S(len, sq);                                    \
    }

/* Move w and q toward each other, each by share of the vector between them. */
#define PULL(q, share)                                          \
    LINK_TO(q)                                                  \
    CVEC_MUL_SCALAR(d, share);                                  \
    CVEC_ADD_TO(w->pos, &d);                                    \
    VU0_VSUB_XYZ_IP(&(q)->pos, 0, &d);

/* PULL with &d bound first, for the left joint only (0x1053A0). With PULL there, 2173 for 2175
 * instructions; with this for the right joint too, 387 words differ (of 2175). */
#define PULL_BOUND(q, share)                                    \
    {                                                           \
        cVec *v_ = &d;                                          \
                                                                \
        LINK_TO(q)                                              \
        CVEC_MUL_SCALAR(d, share);                              \
        CVEC_ADD_TO(w->pos, v_);                                \
        VU0_VSUB_XYZ_IP(&(q)->pos, 0, v_);                      \
    }

/* Keep the link from q to w off the volumes, run body, then keep both ends above the floor and the
 * fixed ones in place. Nothing reads the part it looks up; without the lookup, 2107 for 2175
 * instructions. */
#define LINK_STEP(body)                                         \
    PART_AT(parts2, no)                                         \
    q = &pen[no];                                               \
    penClothAtCkParallel(&w->pos, &q->pos, at);                 \
    body                                                        \
    if (!(cloth->flag & CLOTH_F_NO_FLOOR)) {                    \
        KEEP_ABOVE(q)                                           \
        if (q->pos.y < floor) {                                 \
            q->pos.y = floor;                                   \
        }                                                       \
    }                                                           \
    KEEP_FIXED(w)                                               \
    KEEP_FIXED(q)

/* LINK_STEP on the joint tbl gives w, when it gives one. */
#define SIDE_STEP(tbl, body)                                    \
    if (cloth->tbl != 0) {                                      \
        no = cloth->tbl[i];                                     \
        if (no < 0xFF) {                                        \
            LINK_STEP(body)                                     \
        }                                                       \
    }

/* Keep w off the volumes, with up as the link's other end. */
#define CHECK_VOLUMES(up)                                       \
    {                                                           \
        int hit;                                                \
                                                                \
        if (cloth->flag & CLOTH_F_AT_BORDER) {                  \
            hit = penClothAtCkBorder(&w->pos, up, at);          \
        } else {                                                \
            hit = penClothAtCk(&w->pos, up, at);                \
        }                                                       \
        if (hit) {                                              \
            w->atCk |= 1;                                       \
        }                                                       \
    }

/* Steps the cloth once: moves the pendulum records in pen, then turns and places self's parts to
 * follow them. Does nothing for a cloth without joints (0x104080). In order:
 * - The floor is self's y, or without CLOTH_F_NO_FLOOR 0.03 above the point ChkLine hits between
 *   0.5 above and 10 below self's first child.
 * - func_00107C68 runs when bit 0 of unk2F0 is set (0x1041A8).
 * - Without CLOTH_F_NO_AT, the volumes are built from the owner's parts when the cloth has an owner
 *   and spheres, else from self's (0x1041E8).
 * - The wind's phase steps, without CLOTH_F_NO_WIND by D_003BC7C8 at most, and with CLOTH_F_DRIFT
 *   by unk70 at most.
 * - The swing, without CLOTH_F_NO_SWING: each record moves by its speed (less gravity), by the wind
 *   (without CLOTH_F_NO_WIND, for a cloth with pWindRate, 0x104524) and by the drift (with
 *   CLOTH_F_DRIFT). When the owner, or self without one, is the player, it also moves by the
 *   player's carry and push.
 * - The limit, without CLOTH_F_NO_MAX, for a cloth with pMax: a joint that isn't fixed, at more
 *   than pMax to its parent's link (or to its rest direction, without a parent), keeps a fifth of
 *   the angle past pMax (0x104E14), when that angle is below pi - 0.01 (0x104DF4).
 * - The bundle, without CLOTH_F_NO_BUNDLE, bundleNum times: each joint comes nearer its rest
 *   distance from its left and right joints (without CLOTH_F_NO_SIDE) and from its parent, or from
 *   its part without a parent. Its links, the upper two included, are kept off the volumes.
 * - Last, for each joint: the link gets its rest length back (without CLOTH_F_FREE_LENGTH) and is
 *   kept off the volumes. speed becomes what the record moved by since posOld, times rate, and
 *   times 0.3 when it hit a volume. The part's matrix turns by the angle from the rest direction to
 *   the link's, when that is between 0.01 and pi - 0.01.
 * Without CLOTH_F_NO_FLOOR the swing, the bundle and the last loop keep the records above the
 * floor. All three put a fixed joint back in its place. */
__attribute__((section(".text.PenClothMove")))
void PenClothMove(cObj *self, CLOTH_INFO *cloth, PEN_INFO *pen)
{
    cOmBase *parts;
    cOmBase *parts2;
    PEN_INFO *w;
    PEN_INFO *q;
    float mtx[4][4] __attribute__((aligned(16)));   /* aligned like the vectors below */
    cVec d __attribute__((aligned(16)));
    cVec wind __attribute__((aligned(16)));
    float len;
    float rate;
    float scale;
    cVec n0 __attribute__((aligned(16)));
    cVec n1 __attribute__((aligned(16)));
    float ang;
    unsigned int k;
    unsigned int i;
    unsigned char no;
    unsigned char *joint;
    float floor;
    cVec center __attribute__((aligned(16)));
    float push;
    union {
        int count;
        cVec ret;
    } f __attribute__((aligned(16)));    /* retail keeps both at one stack slot; as two, 316
                                         * words differ (of 2175) */
    CLOTH_AT_INFO *at;

    CVEC_ZERO(d);
    CVEC_ZERO(wind);
    CVEC_ZERO(n0);
    CVEC_ZERO(n1);
    CVEC_ZERO(center);
    push = 0.0f;
    if (cloth->numJoints == 0) {
        return;
    }
    scale = self->scale.y;
    if (cloth->owner != 0) {
        scale = cloth->owner->scale.y;
    }
    floor = self->pos->y;
    /* the first child, through its own local: into parts directly, 62 words differ (of 2175) */
    {
        cOmBase *p;

        f.count = self->partNum;
        if (f.count != 0) {
            p = self->children[0];
        } else {
            p = 0;
        }
        parts = p;
    }
    if (!(cloth->flag & CLOTH_F_NO_FLOOR)) {
        cVec from;
        cVec to;
        cVec hitPos;

        CVEC_ZERO(from);
        CVEC_ZERO(to);
        CVEC_ZERO(hitPos);
        cVec_copy3(&to, parts->pos);
        CVEC_ASSIGN(from, &to);         /* cVec_copy3: 2171 for 2175 instructions */
        from.y += 0.5f;
        to.y -= 10.0f;
        if (ChkLine(&from, &to, &hitPos, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, 1) == 1) {
            floor = hitPos.y + 0.03f;
        }
    }
    if (self->unk2F0 & 1) {
        func_00107C68(self, cloth, pen);
    }
    at = 0;
    /* the cast narrows the load to lbu, as retail does (0x1041C4); without it 1 word differs (of
     * 2175) */
    if (!((unsigned char)cloth->flag & CLOTH_F_NO_AT)) {
        cObj *b = self;

        if (cloth->owner != 0 && cloth->atNum != 0) {
            b = cloth->owner;
        }
        at = penClothAtMake(b, cloth->spheres, cloth->atNum);
    }
    if (!(cloth->flag & CLOTH_F_NO_WIND)) {
        cloth->windSin += fRand0_1() * D_003BC7C8;
        cloth->windSin = Adjust_theta(cloth->windSin);
    }
    if (cloth->flag & CLOTH_F_DRIFT) {
        cloth->windSin += fRand0_1() * cloth->unk70;
        cloth->windSin = Adjust_theta(cloth->windSin);
    }
    joint = cloth->joint;
    for (i = 0; i < cloth->numJoints; i++, joint++) {
        parts = partAt(self, cloth, &f.count, *joint);  /* nothing reads it, here or in the swing's
                                                         * loop: without either, 2159 for 2175
                                                         * instructions */
        w = &pen[*joint];
        w->atCk = 0;
    }
    if (!(cloth->flag & CLOTH_F_NO_SWING)) {
        /* casts: only the fields every actor has are read until the id and class tests below have
         * found the player */
        cGameObj *o = (cGameObj *)cloth->owner;

        if (o == 0) {
            o = (cGameObj *)self;
        }
        /* n0 is still zero here; retail clears it again (0x104324): without, 2171 for 2175
         * instructions */
        vec3_set(&n0.x, 0.0f, 0.0f, 0.0f);
        if (cGameObj_idInRange(o, 0x100, 0x1FF) & 0xFF) {
            if (func_003A5678(D_0041B7E8, o->kindName) == 0) {
                /* cast: the class name says pl00 */
                cVec_copy3(&n0, &((pl00 *)o)->clothCarry);
            }
        }
        if (cGameObj_idInRange(o, 0x100, 0x1FF) & 0xFF) {
            if (func_003A5678(D_0041B7E8, o->kindName) == 0) {
                cVec_copy3(&center, o->pos);
                /* cast: as above */
                push = ((pl00 *)o)->clothPush;
            }
        }
        joint = cloth->joint;
        for (i = 0; i < cloth->numJoints; i++, joint++) {
            parts = partAt(self, cloth, &f.count, *joint);
            w = &pen[*joint];
            /* &w->pos taken before the add: after it, 15 words differ (of 2175) */
            {
                cVec *s_ = &w->pos;

                CVEC_ADD_TO(w->pos, &n0);
                cVec_copy3(&w->posOld, s_);
            }
            if (cloth->pGravity != 0) {
                w->speed.y -= cloth->pGravity[i];
            } else {
                w->speed.y -= cloth->gravity;
            }
            CVEC_ADD_TO(w->pos, &w->speed);
            if (!(cloth->flag & CLOTH_F_NO_WIND) && cloth->pWindRate != 0) {
                BLOW(&D_004615F0)
            }
            if (cloth->flag & CLOTH_F_DRIFT) {
                BLOW(&cloth->drift)
            }
            if (push > 0.0f) {
                cVec away;
                cVec tmp;
                cVec *b_ = &center;     /* &center in the asm: 2173 for 2175 instructions */

                CVEC_ZERO(f.ret);
                cVec *t_ = &tmp;        /* &tmp in the copy: 2173 for 2175 instructions */
                VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &w->pos, b_);
                VU0_LQC2_SQC2_MEM(4, &away, t_);
                vec3_set(&f.ret.x, away.x, 0.0f, away.z);
                cVec_unitOf(&tmp, &f.ret);
                VU0_LQC2_SQC2_MEM(4, &away, &tmp);
                cVec_copy3(&f.ret, &away);
                CVEC_MUL_SCALAR(f.ret, push);
                if (cloth->pWindSin != 0) {
                    ang = capVu0Sin(Adjust_theta(cloth->windSin + cloth->pWindSin[i])) + 0.8f;
                    CVEC_MUL_SCALAR(f.ret, ang);
                }
                CVEC_ADD_TO(w->pos, &f.ret);
            }
            if (!(cloth->flag & CLOTH_F_NO_FLOOR)) {
                float y = floor + w->floorOfs * scale;

                if (w->pos.y < y) {
                    w->pos.y = y;
                    unsigned char no = cloth->parent[i];    /* its own local: the outer no here,
                                                             * 19 words differ (of 2175) */

                    if (no < 0xFF) {
                        PEN_INFO *up;

                        /* nothing reads q or p: without q, 300 words differ (of 2175); without
                         * p, 2170 for 2175 instructions; q instead of up, 2173 for 2175 */
                        q = &pen[no];
                        {
                            cOmBase *p;

                            PART_AT(p, no)
                        }
                        up = &pen[no];
                        if (w->pos.x == up->pos.x && w->pos.z == up->pos.z) {
                            w->pos.x += fRand1_1();
                            w->pos.z += fRand1_1();
                        }
                    }
                }
            }
            KEEP_FIXED(w)
        }
    }
    if (!(cloth->flag & CLOTH_F_NO_MAX) && cloth->pMax != 0) {
        joint = cloth->joint;
        for (i = 0; i < cloth->numJoints; i++, joint++) {
            parts = partAt(self, cloth, &f.count, *joint);
            w = &pen[*joint];
            if (w->flag & 1) {
                continue;
            }
            no = cloth->parent[i];
            if (no < 0xFF) {
                PART_AT(parts2, no)
                q = &pen[no];
                cVec_copy3(parts->pos, &q->pos);
                subTo(&f.ret, &q->pos, parts2->pos);
                cVec_copy3(&n0, &f.ret);
                if (IS_ZERO(n0)) {
                    cVec_copy3(&n0, &w->normal);
                } else {
                    NORMALIZE(n0)
                }
            } else {
                capVu0ApplyMatrixXYZ(&n0, parts->mtx, &w->normal);
                NORMALIZE(n0)
            }
            {
                cVec *b_ = parts->pos;  /* in the call: 11 words differ (of 2175) */

                subTo(&f.ret, &w->pos, b_);
            }
            cVec_copy3(&n1, &f.ret);
            {
                float sq = n1.x * n1.x + n1.y * n1.y + n1.z * n1.z;

                FPU_SQRT_S(len, sq);    /* __builtin_sqrtf: 2183 for 2175 instructions */
            }
            if (IS_ZERO(n1)) {
                cVec_copy3(&n1, &w->normal);
            } else {
                NORMALIZE(n1)
            }
            ang = capVu0Acos(sceVu0InnerProduct(&n0, &n1));
            rate = cloth->pMax[i];      /* a local of its own: 2174 for 2175 instructions */
            if (ang > rate && ang < 3.1315928f) {
                rate = ang * 0.2f + rate * 0.8f;
                sceVu0OuterProduct(&d, &n0, &n1);
                {
                    float *origin = D_003BD880; /* in the call: 4 words differ (of 2175) */

                    func_0015AF30(mtx, &d.x, origin, rate);
                }
                capVu0ApplyMatrixXYZ(&w->pos, &mtx[0][0], &n0);
                CVEC_MUL_SCALAR(w->pos, len);
                CVEC_ADD_TO(w->pos, parts->pos);
                q = &pen[no];           /* nothing reads it; without it, 14 words differ (of
                                         * 2175) */
            }
        }
    }
    if (!(cloth->flag & CLOTH_F_NO_BUNDLE)) {
        for (k = 0; k < cloth->bundleNum; k++) {
            joint = cloth->joint;
            for (i = 0; i < cloth->numJoints; i++, joint++) {
                parts = partAt(self, cloth, &f.count, *joint);
                w = &pen[*joint];
                if (!(cloth->flag & CLOTH_F_NO_SIDE)) {
                    SIDE_STEP(pUpLeft, )
                    SIDE_STEP(pUpRight, )
                    SIDE_STEP(pLeft, PULL_BOUND(q, (len * 0.5f - w->lengthL * scale)
                                                       * cloth->stretchy / len))
                    SIDE_STEP(pRight, PULL(q, (len * 0.5f - w->lengthR * scale)
                                                  * cloth->stretchy / len))
                }
                no = cloth->parent[i];
                if (no < 0xFF) {
                    LINK_STEP(PULL(q, (len - w->length * scale) * 0.5f * cloth->stretchy / len))
                } else {
                    CHECK_VOLUMES(parts->pos)
                    subTo(&f.ret, parts->pos, &w->pos);
                    cVec_copy3(&d, &f.ret);
                    {
                        float sq = d.x * d.x + d.y * d.y + d.z * d.z;

                        /* __builtin_sqrtf: 2181 for 2175 instructions */
                        FPU_SQRT_S(len, sq);
                    }
                    CVEC_MUL_SCALAR(d, (len - w->length * scale) * 0.5f * cloth->stretchy / len);
                    CVEC_ADD_TO(w->pos, &d);
                    if (!(cloth->flag & CLOTH_F_NO_FLOOR)) {
                        float y = floor + w->floorOfs * scale;

                        if (w->pos.y < y) {
                            w->pos.y = y;
                        }
                    }
                    KEEP_FIXED(w)
                }
            }
        }
    }
    joint = cloth->joint;
    for (i = 0; i < cloth->numJoints; i++, joint++) {
        parts = partAt(self, cloth, &f.count, *joint);
        w = &pen[*joint];
        no = cloth->parent[i];
        q = 0;
        if (no < 0xFF) {
            PART_AT(parts2, no)         /* nothing reads it; without it, 2163 for 2175
                                         * instructions */
            q = &pen[no];
            cVec_copy3(parts->pos, &q->pos);
        }
        if (!(cloth->flag & CLOTH_F_FREE_LENGTH)) {
            subTo(&f.ret, &w->pos, parts->pos);
            cVec_copy3(&d, &f.ret);
            if (IS_ZERO(d)) {
                copyNormal(&d, w);
            } else {
                NORMALIZE(d)
            }
            CVEC_MUL_SCALAR(d, w->length * scale);
            {
                cVec tmp;

                VU0_LQC2_SQC2_MEM(4, &tmp, parts->pos);
                CVEC_ADD_TO(tmp, &d);   /* addTo: 2 words differ (of 2175) */
                VU0_LQC2_SQC2_MEM(4, &f.ret, &tmp);
            }
            cVec_copy3(&w->pos, &f.ret);
        }
        if (q != 0) {
            CHECK_VOLUMES(&q->pos)
        } else {
            CHECK_VOLUMES(parts->pos)
        }
        if (!(cloth->flag & CLOTH_F_NO_FLOOR)) {
            KEEP_ABOVE(q)
        }
        KEEP_FIXED(w)
        rate = cloth->pRate != 0 ? cloth->pRate[i] : cloth->rate;
        if (w->atCk & 1) {
            rate *= 0.3f;
        }
        subTo(&f.ret, &w->pos, &w->posOld);
        cVec_copy3(&w->speed, &f.ret);
        CVEC_MUL_SCALAR(w->speed, rate);
        capVu0ApplyMatrixXYZ(&n0, parts->mtx, &w->normal);
        NORMALIZE(n0)
        subTo(&f.ret, &w->pos, parts->pos);
        cVec_copy3(&n1, &f.ret);
        if (IS_ZERO(n1)) {
            cVec_copy3(&n1, &w->normal);
        } else {
            NORMALIZE(n1)
        }
        cVec_copy3(&d, parts->pos);
        ang = capVu0Acos(sceVu0InnerProduct(&n0, &n1));
        if (ang > 0.01f && ang < 3.1315928f) {
            sceVu0OuterProduct(&n0, &n0, &n1);
            func_0015AF30(mtx, &n0.x, D_003BD880, ang);
            MtxMultiply(parts->mtx, &mtx[0][0], parts->mtx);
        }
        parts->mtx[12] = d.x;
        parts->mtx[13] = d.y;
        parts->mtx[14] = d.z;
    }
}

}
