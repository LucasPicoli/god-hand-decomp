/* sn-2.95.3-136 matched TU. */

/* A five-row gauge screen: three cIDBase displays (the screen at 0x000, an
 * overlay at 0x170, the rows at 0x290) and a full-screen backdrop quad. */
#include "godhand/cIDBase.h"
#include "godhand/vu0.h"

#define GAUGE_ROWS          5
#define GAUGE_ROW_STEP      0x1A        /* pixels between rows */
#define GAUGE_OVERLAY_ON    1

extern int D_003C2388;
extern int D_003C11B0;
extern void *cIDManager_getTexAddr(int a, int b, int c);





extern void *Gp_draw_polyFT4(void *v, unsigned int col, int n, void *tex,
                             int t0, int t1, void *cfg, int t3, int extra);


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

/* Lay out the visible gauge rows (y offset, alpha from the level, shown number),
 * draw the three displays, then the backdrop quad. */
__attribute__((section(".text.GaugeScreen_draw")))
void GaugeScreen_draw(char *self)
{
    char cfg[0x50];
    float v[4][4];
    float ta[4];
    float tb[4];
    float tmp[4];
    void *tex;
    void *r;
    char *z;
    int i;
    unsigned short k;
    short *level;
    int *number;
    cIDBaseObj *rows;
    cIDBaseEnt *ent;

    rows = (cIDBaseObj *)(self + 0x290);
    level = (short *)(self + 0x2E0);
    number = (int *)(self + 0x2EC);
    for (k = 0; k < GAUGE_ROWS; k++) {
        int n;
        if (*(short *)((int)level + (k << 1)) != 0) {
            ent = cIDBase_getIDWork(rows, 0);
            ent->posY = cIDBase_getIDWork(rows, 0)->src->posY - (float)(k * GAUGE_ROW_STEP);
            cIDBase_getIDWork(rows, 0)->colorBase.c[3] = (int)((float)*(short *)((int)level + (k << 1)) / 20.0f * 256.0f);
            ent = cIDBase_getIDWork(rows, 0);
            n = *(int *)((int)number + (k << 2));
            ent->number = n;
            cIDBase_move(rows);
            cIDBase_trans(rows);
        }
    }
    if (*(signed char *)(self + 0x5A) == GAUGE_OVERLAY_ON) {
        cIDBase_trans((cIDBaseObj *)(self + 0x170));
    }
    cIDBase_trans((cIDBaseObj *)self);

    *(int *)(cfg + 0x0) = 1;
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

    tex = cIDManager_getTexAddr(D_003C2388, 5, 3);

    SetVec4(v[0], ta[0], ta[1], 0.0f);
    SetVec4(v[1], tb[0], ta[1], 0.0f);
    SetVec4(v[2], ta[0], tb[1], 0.0f);
    SetVec4(v[3], tb[0], tb[1], 0.0f);

    *(int *)(cfg + 0x4) = 0;
    *(int *)(cfg + 0x8) = 0;
    *(float *)(cfg + 0xC) = 1.0f;
    *(float *)(cfg + 0x10) = 0.875f;

    r = Gp_draw_polyFT4(v, 0x80808080, 1, tex, D_003C11B0, 0x1CF0, cfg, 0, 5);
    if (r != 0) {
        *(long *)((char *)r + 0x1A0) = 0x3001D;
    }
}
