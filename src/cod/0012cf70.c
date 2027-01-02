/* sn-2.95.3-136 matched TU. */
#include "godhand/cScrSpriteDraw.h"
#include "godhand/cIDManager.h"
#include "godhand/globals.h"
#include "godhand/cIDBase.h"
#include "godhand/cModelFn.h"
#include "godhand/ptrVec.h"

extern void func_0032A6D0(void *x, int mode, short v);
extern int D_0041D5A8;

/* sn-2.95.3-136 candidate. */

__attribute__((section(".text.func_00383C70")))
void func_00383C70(void *a0, char *p, unsigned char flag)
{
    unsigned short *q;
    unsigned short *r;
    char *c;
    void *h;
    void *t;
    int mode;
    int i;
    int j;

    if (flag != 0) {
        q = (unsigned short *)(p + 0x26);
        mode = 1;
    } else {
        q = (unsigned short *)(p + 0x1C);
        mode = 0;
    }
    if (*(unsigned char *)(p + 4) == 0) {
        r = q + 1;
        for (j = 3; j >= 0; j--) {
            *r = *q;
            r++;
        }
    } else {
        if (MixChannel_isUniform(a0, p) != 0) {
            *q = q[*(unsigned char *)(p + 4)];
        }
    }
    if ((*(unsigned char *)(p + 3) & 1) != 0) {
        c = p + 0xA4;
        h = *(void **)(c + 0x20);
        if (h != 0) {
            if (*(unsigned char *)(p + 4) != 0) {
                t = func_0032DCD0(h, *(unsigned char *)(p + 4) - 1);
                func_0032A6D0(t, mode, q[*(unsigned char *)(p + 4)]);
            } else {
                if (*(int *)(c + 8) > 0) {
                    i = 0;
                    do {
                        t = func_0032DCD0(*(void **)(c + 0x20), i);
                        i++;
                        func_0032A6D0(t, mode, q[1]);
                        q++;
                    } while (i < *(int *)(c + 8));
                }
            }
        }
    } else {
        h = *(void **)(p + 0x64);
        if (h != 0) {
            func_0032A6D0(h, mode, *q);
        }
    }
}

/* sn-2.95.3-136 candidate. */

static __inline__ long inrange(unsigned short k, int lo, int hi)
{
    long c;
    int t;
    c = 0;
    if (k >= lo) {
        t = (k < hi);
        c = t;
    }
    return c;
}

__attribute__((section(".text.func_00308BC0")))
void func_00308BC0(char *a0)
{
    cModel *m;
    char *n;
    char **p;
    unsigned short k;
    long found;
    int i;
    int off;

    for (i = 0; i < 0x20; i++) {
        off = i * 4;
        m = *(cModel **)(a0 + off); /* (cModel **): a0 is a table of model pointers */
        if (m != 0) {
            n = (char *)cModel_getMeshPtr(m, 0);
            while (n != 0) {
                *(unsigned int *)(n + 0x380) =
                    *(unsigned int *)(n + 0x380) & 0xFFFFFFFE;
                n = *(char **)(n + 0x404);
            }
        }
    }
    /* (char **): the list entries are objects, read here by raw offsets */
    p = (char **)D_00754C58.v->begin;
    /* (char **): as for begin */
    while (p < (char **)D_00754C58.v->end) {
        found = 0;
        k = *(unsigned short *)(*p + 0x2FE);
        if ((inrange(k, 0x100, 0x1FF) & 0xFF) || (inrange(k, 0x200, 0x300) & 0xFF) ||
            (inrange(k, 0x300, 0x500) & 0xFF) || (inrange(k, 0x500, 0x600) & 0xFF))
            found = 1;
        if (found & 0xFF) {
            *(int *)(*p + 0x5A0) = *(int *)(*p + 0x5A0) & ~2;
        }
        p++;
    }
}

/* sn-2.95.3-136 candidate. */
#include "godhand/vu0.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cGameObj.h"

/* Construct a board body on obj: its matrix, obj's position and rotation, the two offsets, the two
 * sides made positive and the face. */
__attribute__((section(".text.func_0012CF70")))
cCollisionScrollSolid *func_0012CF70(cCollisionScrollSolid *self, struct cGameObj *obj, float *mtx,
                                     cVec *v1, cVec *v2, float f12, float f13,
                                     const cCollFace *face)
{
    cVec *p;
    float x;
    float y;
    int i;

    self->vt = &D_0041D5A8;
    self->flags = 0;
    VU0_SQC2_VF0(self, 0x10);
    VU0_SQC2_VF0(self, 0x20);
    self->mtx = 0;
    self->owner = 0;
    self->next = 0;
    self->idNum = 0;
    func_003A52F0(self->ids, 0, sizeof(self->ids));
    self->vt = &D_0041D580;
    VU0_SQC2_VF0(self, 0x60);
    VU0_SQC2_VF0(self, 0x70);
    VU0_SQC2_VF0(self, 0x80);
    VU0_SQC2_VF0(self, 0x90);
    p = self->u.board.corner;
    i = 3;
    do {
        VU0_SQC2_VF0(p, 0x0);
        p++;
    } while (--i != -1);
    self->mtx = mtx;
    self->type = 1;
    self->owner = obj;

    cVec_copy3(&self->pos, obj->pos);
    cVec_copy3(&self->unk70, v1);
    cVec_copy3(&self->rot, &obj->rot);
    cVec_copy3(&self->unk90, v2);

    x = f12;
    if (x < 0.0f) x = -x;
    self->u.board.size[0] = x;
    y = f13;
    if (y < 0.0f) y = -y;
    self->u.board.size[1] = y;

    self->u.board.face = *face;
    self->u.board.face.unk8 = 0xFFFF;
    self->u.board.face.unkB = 0;
    self->u.board.face.unkA = 0;
    self->flags |= 5;
    return self;
}

/* sn-2.95.3-136 candidate. */

#include "godhand/drawPrim.h"
#include "godhand/gpPoly.h"

static __inline__ void SetVec4(float *d, float x, float y, float z)
{
    d[0] = x;
    d[1] = y;
    d[2] = z;
    d[3] = 1.0f;
}

static __inline__ void CopyVec3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

#include "godhand/DogRace.h"

__attribute__((section(".text.func_001ECC48")))
void func_001ECC48(DogRaceResult *result)
{
    char *self = (char *)result; /* read as bytes below */
    cScrTexCfg cfg;
    float v[4][4];
    float ta[4];
    float tb[4];
    float tmp[4];
    void *tex;
    GpPolyFT4Pkt *r;
    char *z;
    int i;

    cfg.mode = SCR_TEX_RECT;
    z = (char *)v;
    i = 3;
    do {
        VU0_SQC2_VF0(z, 0x0);
        z += 0x10;
    } while (--i != -1);
    VU0_SQC2_VF0((char *)ta - 0xA0, 0xA0);
    VU0_SQC2_VF0((char *)ta - 0xA0, 0xB0);

    SetVec4(tmp, -1.0f, -1.0f, 0.0f);
    CopyVec3(ta, tmp);
    SetVec4(tmp, 513.0f, 448.0f, 0.0f);
    CopyVec3(tb, tmp);

    tex = cIDManager_getTexAddr(D_003C2388, 0x14, 1);

    SetVec4(v[0], ta[0], ta[1], 0.0f);
    SetVec4(v[1], tb[0], ta[1], 0.0f);
    SetVec4(v[2], ta[0], tb[1], 0.0f);
    SetVec4(v[3], tb[0], tb[1], 0.0f);

    cfg.u0 = 0.0f;
    cfg.v0 = 0.0f;
    cfg.u1 = 1.0f;
    cfg.v1 = 0.875f;

    r = Gp_draw_polyFT4(v, 0x80808080, 1, tex, D_003C11B0, 0x1CF0, &cfg, 0, 5);
    if (r != 0) {
        r->test.data = SCR_PKT_TAG;
    }
    cIDBase_trans((cIDBaseObj *)(self + 0x10));
}
