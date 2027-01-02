/* sn-2.95.3-136 matched TU. */
#include "godhand/cArea.h"
#include "godhand/cIDBase.h"

/* sn-2.95.3-136 matched TU.
 * compile_units: {"path": "src/cod/001f8550.c", "compiler": "sn-2.95.3-136",
 *                 "c_flags_add": ["-f=-ffast-math"], "fp_hazard_rules": "sqrt"} */

/* func_001F8550 — XZ-cylinder containment test. Return 1 when the point at a1
 * lies inside the cylinder at a0: the height band a0[1]..a0[1]+a0[2], and the
 * XZ radius a0[3] about the centre (a0[4], a0[5]). Return 0 otherwise. */

/* Is point `pt` inside the circle area: inside the height band, then within `radius` of the
 * centre in XZ. 1 if so, else 0. */
__attribute__((section(".text.func_001F8550")))
int func_001F8550(cArea *self, float *pt) {
    float y = self->y;
    float py = pt[1];
    float h = self->height;
    float t, dx, dz, d;
    int r;
    t = y + h;
    if (py < y) goto zero;
    r = 0;
    if (t < py) goto ret;
    dx = pt[0] - self->corner[0].x;
    dz = pt[2] - self->corner[0].z;
    d = __builtin_sqrtf(dx * dx + dz * dz);
    do { } while (0);
    r = 1;
    if (d < self->radius) goto ret;
zero:
    return 0;
ret:
    return r;
}

/* sn-2.95.3-136 matched TU.
 * compile_units: {"path": "src/cod/002abc30.c", "compiler": "sn-2.95.3-136",
 *                 "c_flags_add": ["-f=-ffast-math"], "fp_hazard_rules": "sqrt"} */

/* func_002ABC30 — clear the 0xA2 counter, set or clear flag 0x2000 from the
 * two 0x6C/0x6E counts, then sum the 2D leg lengths of the point list at
 * p[0x0] into the float at p[0x9C].
 *
 * The three do{}while(0) barriers are LOAD-BEARING. Each one holds one
 * instruction of the loop tail in retail's order. Do not flatten them. */

__attribute__((section(".text.func_002ABC30")))
void func_002ABC30(cIDBaseObj *self, cIDBaseEnt *ent) {
    cIDBaseSrc *src = ent->src;
    int n0 = src->unk6C;
    int n2 = src->pathNum;
    int cnt;
    float *v;
    ent->jit[1] = 0;
    if (src->unk5D == 0) {
        int ok = (n0 >= 2 && n2 >= 2);
        int bad = ok ^ 1;
        if (bad)
            ent->flags = ent->flags | 0x2000;
        else
            ent->flags = ent->flags & ~0x2000;
    }
    cnt = n2 - 3;
    ent->pathLen = 0.0f;
    if (cnt > 0) {
        v = (float *)ent->part[0]; /* read as plain floats below */
        do {
            float dx = __builtin_fabsf(v[2] - v[4]);
            float dy = __builtin_fabsf(v[3] - v[5]);
            float t;
            float s = __builtin_sqrtf(dx * dx + dy * dy);
            do { } while (0);
            t = ent->pathLen;
            do { } while (0);
            v += 2;
            cnt--;
            do { } while (0);
            ent->pathLen = t + s;
        } while (cnt != 0);
    }
}
