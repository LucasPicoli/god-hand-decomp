/* include/godhand/cVecType.h - the four-float vector every record uses,
 * and its plain helpers. cVec.h has the vector macros. */
#ifndef GODHAND_CVECTYPE_H
#define GODHAND_CVECTYPE_H

/* A position or direction. w is 1.0 for a point and unused for a direction. */
typedef struct cVec {
    float x, y, z, w;
} cVec;

/* Copy x, y and z and leave w alone. Skips the copy when both point at one vector. */
static __inline__ void cVec_copy3(cVec *d, const cVec *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* The same without the test for d being s: retail has none at 0x130674 to 0x130688. With
 * cVec_copy3, func_001311A0 is 799 for 795 instructions and cCollisionScroll_testBallTri 697 for
 * 696. */
static __inline__ void cVec_copyXYZ(cVec *d, const cVec *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Set all four components. */
static __inline__ void cVec_set4(cVec *v, float x, float y, float z, float w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

/* The squared distance between a and b (x, y and z). */
static __inline__ float cVec_distSq(cVec *a, cVec *b) {
    return (a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y)
         + (a->z - b->z) * (a->z - b->z);
}

extern cVec D_005681E0;
extern cVec D_005681F0;
extern cVec D_00568200;
extern cVec D_00568210;
extern cVec D_00568220;
extern cVec D_00568230;
extern cVec D_00583F00[2];
/* (0, 0, 0, 1) once func_003079C8 has run; zero before (.bss). Used as the
 * origin point (0, 0, 0, 1). */
extern cVec D_00747B00;

#endif
