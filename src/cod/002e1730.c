/* sn-2.95.3-136 matched TU. */

#include "godhand/cNode.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"

/* Run o's method 16. casts: cVtEnt's pfn is untyped; 0xF0 is o's vtable pointer. */
#define VCALL16(o) \
    ((void (*)(void *))(*(cVtEnt **)((o) + 0xF0))[16].pfn) \
        ((o) + (*(cVtEnt **)((o) + 0xF0))[16].delta)

__attribute__((section(".text.func_002E1730")))
void func_002E1730(void *a0)
{
    /* The node's scale, its colour and the pulsed scale. */
    cVec buf[3] __attribute__((aligned(16)));
    char *s0 = (char *)a0;
    int f;
    unsigned char s1;
    int s2;
    float h;
    float t;
    float r, g, b, a;

    if (*(int *)(s0 + 0x11C) & 0x800000)
        return;
    f = *(int *)(*(char **)(s0 + 0x110) + 4);
    if (f < 0) {
        if (!(f & 0x40000000))
            VCALL16(s0);
        CopyVec16From20_B62E0(buf, a0);
        s1 = *(unsigned char *)(s0 + 0x247);
        s2 = *(int *)(s0 + 0x118);
        /* (cVec *): s0 is an untyped char *; its colour is at 0x188, put back below. */
        buf[1] = *(cVec *)(s0 + 0x188);
        VU0_LQC2(4, buf, 0);
        VU0_SQC2(4, buf, 0x20);
        {
            char *p = *(char **)(s0 + 0x110);

            h = *(float *)(p + 0x29C);
            if (*(unsigned char *)(p + 0x295) != 0)
                h = h + capVu0Sin(*(float *)(s0 + 0x258)) * (float)*(unsigned char *)(*(char **)(s0 + 0x110) + 0x294) * 0.0784313753f;
        }
        t = h * 0.0500000007f + 1.0f;
        buf[2].x = buf[2].x * t;
        buf[2].y = buf[2].y * t;
        cNode_setLocalScale(a0, &buf[2]);
        {
            char *p = *(char **)(s0 + 0x110);

            *(unsigned char *)(s0 + 0x247) = *(unsigned char *)(p + 0x296);
            if (*(int *)(p + 4) & 0x8000000)
                *(int *)(s0 + 0x118) = *(int *)(s0 + 0x25C);
        }
        {
            char *p;

            if (*(int *)(*(char **)(s0 + 0x110) + 4) & 0x20000000) {
                g = 1.0f;
                r = g;
                b = g;
            } else {
                r = buf[1].x;
                g = buf[1].y;
                b = buf[1].z;
            }
            p = *(char **)(s0 + 0x110);
            a = 1.0f;
            if (!(*(int *)(p + 4) & 0x10000000))
                a = buf[1].w;
            *(float *)(s0 + 0x188) = (float)*(unsigned char *)(p + 0x298) * 0.00392156886f * r;
            *(float *)(s0 + 0x18C) = (float)*(unsigned char *)(p + 0x299) * 0.00392156886f * g;
            *(float *)(s0 + 0x190) = (float)*(unsigned char *)(p + 0x29A) * 0.00392156886f * b;
            if (*(unsigned char *)(p + 0x29B) == 0)
                *(float *)(s0 + 0x194) = a;
            else
                *(float *)(s0 + 0x194) = a * (float)*(unsigned char *)(p + 0x29B) * 0.00392156886f;
        }
        VCALL16(s0);
        cNode_setLocalScale(a0, buf);
        /* (cVec *): the colour again. */
        *(cVec *)(s0 + 0x188) = buf[1];
        *(unsigned char *)(s0 + 0x247) = s1;
        *(int *)(s0 + 0x118) = s2;
        if (*(int *)(*(char **)(s0 + 0x110) + 4) & 0x40000000)
            VCALL16(s0);
    } else {
        VCALL16(s0);
    }
}
