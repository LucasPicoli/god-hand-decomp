/* include/godhand/cEmLinked.h - an enemy that can be pushed along by a linked object. */
#ifndef GODHAND_CEMLINKED_H
#define GODHAND_CEMLINKED_H

#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cloth.h"
#include "godhand/vu0.h"

typedef struct cEmLinked {
    cEm00 base;                         /* 0x0000 */
    char unk1980[0x2130 - 0x1980];
    CLOTH_INFO cloth;                   /* 0x2130; the link sets its drift (0x2190) */
    cGameObj *link;                     /* 0x21B0 */
    int linkPart;                       /* 0x21B4 number of the link's child the enemy hangs on */
} cEmLinked;
typedef char cEmLinked_chk_cloth[((int)&((cEmLinked *)0)->cloth == 0x2130) ? 1 : -1];
typedef char cEmLinked_chk_link[((int)&((cEmLinked *)0)->link == 0x21B0) ? 1 : -1];

/* d = a - b: CVEC_SET_SUB (cVec.h, with its CVEC_TEMPS) with the temporary zeroed and subtracted in
 * two statements (VU0_VSUB_XYZ_MEM). With CVEC_SET_SUB, 4 words of 185 differ in func_0027AE10 and
 * in func_00284068. */
#define EMLINK_SET_SUB(d, a, b)                                 \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

typedef void (*EmLinkFn)(void *);

/* Run the cloth of a linked enemy with its own pendulum records (00276e90.c). */
void func_0027B240(char *self);
void func_002844A0(char *self);

#endif
