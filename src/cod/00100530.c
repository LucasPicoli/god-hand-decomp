/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 matched TU. */

/* cGameObj_followTarget - per-frame parent/attach fix-up for a cModel-ish object.
 * Byte-matched with sn-2.95.3-136 (project c_flags, -f=-freorder-blocks on). */

extern void cPartner_moveHover(void *a0);

#include "godhand/vu0.h"
#include "godhand/cloth.h"
#include "godhand/gameWork.h"
#include "godhand/cModelFn.h"
#include "godhand/player.h"

__attribute__((section(".text.cGameObj_followTarget")))
void cGameObj_followTarget(void *a0)
{
    unsigned char frame[0x40] __attribute__((aligned(16)));
    char *s0 = (char *)a0;
    char *vt;
    char *o1;
    char *o2;
    char *o3;
    char *part0;
    char *partN;
    char *part0b;
    char *partNb;
    char *p;
    char *d1, *s1;
    char *d2, *s2;
    char *d3, *s3;
    int n1, n2, n3, n4;
    int i1, i2, i3;
    unsigned char ok1, ok2, ok3, ok4;

    if (*(unsigned short *)(s0 + 0x2FE) == 0x101) goto chk101;
    if ((D_00747A78 & 0x40000000) == 0) goto joined;
    return;
chk101:
    if (D_00747A78 >= 0) goto joined;
    if ((*(int *)((char *)&D_00747A78 + 0xC) & 0x20000000) == 0) return;
joined:

    switch (*(unsigned char *)(s0 + 0x2F4)) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        vt = *(char **)(s0 + 0x214);
        (*(void (**)(void *))(vt + 0x5C))(s0 + *(short *)(vt + 0x58));
        break;
    }

    if (*(int *)(s0 + 0x2F0) & 2) {
        if (*(int *)(s0 + 0x20D0) == 0) goto tail;
        VU0_SQC2_VF0(frame, 0x0);
        ok1 = ((*(int *)(frame + 0x10) = n1 = *(unsigned char *)(s0 + 0x2B4)), (0 >= 0 && 0 < n1));
        if (ok1) part0 = *(char **)(*(int *)(s0 + 0x278) + 0 * 4); else part0 = 0;
        o1 = *(char **)(s0 + 0x20D0);
        i1 = *(int *)(s0 + 0x20D4);
        ok2 =
            ((*(int *)(frame + 0x10) = n2 = *(unsigned char *)(o1 + 0x2B4)), (i1 >= 0 && i1 < n2));
        if (ok2) partN = *(char **)(*(int *)(o1 + 0x278) + i1 * 4); else partN = 0;
        if (part0 != 0) {
            /* o1/i1/n2 are deliberately re-used below for the vector-temp
             * pointers: one C variable per retail hard register.  Splitting
             * them into fresh locals changes the register allocation. */
            o1 = (char *)(frame + 0x20);          /* &tmp (sret slot) */
            if (partN != 0) {
                i1 = *(int *)(partN + 0xF0);      /* partN xform */
                n2 = *(int *)(part0 + 0xF0);      /* part0 xform */
                VU0_SQC2_VF0(frame, 0x30);
                VU0_LQC2(4, (char *)i1, 0x0);
                VU0_LQC2(5, (char *)n2, 0x0);
                VU0_VSUB_XYZ(4, 4, 5);
                VU0_SQC2(4, frame, 0x30);
                VU0_LQC2(4, frame + 0x30, 0x0);
                VU0_SQC2(4, frame, 0x20);
                if ((char *)frame != o1) {
                    *(float *)(frame + 0x0) = *(float *)(frame + 0x20);
                    *(float *)(frame + 0x4) = *(float *)(frame + 0x24);
                    *(float *)(frame + 0x8) = *(float *)(frame + 0x28);
                }
                i2 = 0;
                p = *(char **)(s0 + 0x144);
                if (*(unsigned char *)(s0 + 0x2B4) != 0) {
                    do {
                        i2++;
                        *(float *)(p + 0xB0) = *(float *)(p + 0xB0) + *(float *)(frame + 0x0);
                        *(float *)(p + 0xB4) = *(float *)(p + 0xB4) + *(float *)(frame + 0x4);
                        *(float *)(p + 0xB8) = *(float *)(p + 0xB8) + *(float *)(frame + 0x8);
                        p = *(char **)(p + 0x144);
                    } while (i2 < *(unsigned char *)(s0 + 0x2B4));
                }
                /* casts: the actor has no type here */
                func_00107C68((struct cObj *)s0, (CLOTH_INFO *)(s0 + 0x2050),
                              (PEN_INFO *)(s0 + 0x4D0));
            }
        }
    }

    o2 = *(char **)(s0 + 0x20D0);
    if (o2 != 0) {
        i3 = *(int *)(s0 + 0x20D4);
        ok3 = ((*(int *)(frame + 0x0) = n3 = *(unsigned char *)(o2 + 0x2B4)), (i3 >= 0 && i3 < n3));
        if (ok3) partNb = *(char **)(*(int *)(o2 + 0x278) + i3 * 4); else partNb = 0;

        d1 = *(char **)(s0 + 0xF0);
        s1 = *(char **)(*(char **)(s0 + 0x20D0) + 0xF0);
        if (d1 != s1) {
            *(float *)(d1 + 0) = *(float *)(s1 + 0);
            *(float *)(d1 + 4) = *(float *)(s1 + 4);
            *(float *)(d1 + 8) = *(float *)(s1 + 8);
        }
        if (partNb != 0) {
            ok4 =
                ((*(int *)(frame + 0x0) = n4 = *(unsigned char *)(s0 + 0x2B4)), (0 >= 0 && 0 < n4));
            if (ok4) part0b = *(char **)(*(int *)(s0 + 0x278) + 0 * 4); else part0b = 0;
            d2 = *(char **)(part0b + 0xF0);
            s2 = *(char **)(partNb + 0xF0);
            if (d2 != s2) {
                *(float *)(d2 + 0) = *(float *)(s2 + 0);
                *(float *)(d2 + 4) = *(float *)(s2 + 4);
                *(float *)(d2 + 8) = *(float *)(s2 + 8);
            }
        }
        d3 = s0 + 0x100;
        s3 = partNb + 0x100;
        if (d3 != s3) {
            *(float *)(d3 + 0) = *(float *)(s3 + 0);
            *(float *)(d3 + 4) = *(float *)(s3 + 4);
            *(float *)(d3 + 8) = *(float *)(s3 + 8);
        }
        o3 = *(char **)(s0 + 0x20D0);
        *(float *)(s0 + 0x24C) = *(float *)(o3 + 0x24C);
        *(unsigned int *)(s0 + 0x250) &= ~0x10;
        *(unsigned int *)(s0 + 0x250) |= *(unsigned int *)(o3 + 0x250) & 0x10;
        if (*(unsigned int *)(o3 + 0x250) & 0x10000)
            *(unsigned int *)(s0 + 0x250) |= 0x10000;
        else
            *(unsigned int *)(s0 + 0x250) &= ~0x10000;
    }

tail:
    cModel_calcParts((cModel *)s0); /* (cModel *): s0 is a char * here, for its raw offsets */
    cPartner_moveHover(s0);
    if (*(unsigned short *)(s0 + 0x2FE) == 0x101) {
        char *g = (char *)Getplayer();
        *(int *)(g + 0x650) = 0;
        *(int *)(g + 0x654) = 0;
        *(int *)(g + 0x658) = 0;
    }
}
