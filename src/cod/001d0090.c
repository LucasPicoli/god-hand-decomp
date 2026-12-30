#include "godhand/cObj.h"
#include "godhand/cGameObj.h"
#include "godhand/gameWork.h"
#include "godhand/sideCounter.h"
/* sn-2.95.3-136 matched TU. */

extern char D_0061B644;

__attribute__((section(".text.setColorScrollLayer")))
void setColorScrollLayer(int id, float r, float g, float b) {
    char **a2;
    unsigned int n;
    /* (char **): the list entries are objects, read here by raw offsets */
    a2 = (char **)D_00754C38.list.v->begin;
    /* (char **): the list end, to compare with a2 */
    if (a2 != (char **)D_00754C38.list.v->end) {
        do {
            n = *(unsigned char *)(*a2 + 0x2FD);
            if (id == n) {
                *(float *)(*a2 + 0x240) = r;
                *(float *)(*a2 + 0x244) = g;
                *(float *)(*a2 + 0x248) = b;
                *(float *)(*a2 + 0x310) = r;
                *(float *)(*a2 + 0x314) = g;
                *(float *)(*a2 + 0x318) = b;
            }
            a2++;
        /* (char **): the list end, to compare with a2 */
        } while (a2 != (char **)D_00754C38.list.v->end);
    }
}

__attribute__((section(".text.classPAD_WORK_Pad_act_set")))
void classPAD_WORK_Pad_act_set(char *o, unsigned int v, unsigned int w) {
    unsigned char *p = (unsigned char *)(o + 0x160);
    unsigned int i = 0;
    while (*p != 0) {
        i++;
        if (i >= 0x20) return;
        p += 0x10;
    }
    p[0] = v >> 24;
    p[1] = v >> 16;
    p[2] = v >> 8;
    p[3] = v;
    *(short *)(p + 6) = w >> 16;
    *(short *)(p + 4) = w + 1;
    *(short *)(p + 0xA) = 0;
    *(short *)(p + 0xC) = 0;
}

__attribute__((section(".text.func_001D0090")))
void func_001D0090(cObj *o, int v) {
    float *d = (float *)((char *)o + 0x490);
    char *n = *(char **)((char *)o + 0x600);
    unsigned int f;
    if (n != 0) {
        float *s = *(float **)(n + 0xF0);
        if (d != s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
    }
    *(float *)((char *)o + 0x24C) = 1.0f;
    f = *(unsigned int *)((char *)o + 0x250) & 0xFFFFFFEFU;
    *(unsigned int *)((char *)o + 0x250) = f;
    *(int *)((char *)o + 0x670) = v;
    o->phase = 0xF;
    *(int *)((char *)o + 0x600) = 0;
    *(int *)((char *)o + 0x630) = 0;
    o->mode = 0;
    o->step = 0;
    o->stepArg = 0;
}

/* compiler: sn-2.95.3-136 ; extra keys: none */


__attribute__((section(".text.func_002FA470")))
void func_002FA470(int susp) {
    void **cur;
    char *o;
    long ok;
    int tmp;
    int st1;
    int st2;

    cur = D_00754C30.v->begin;
    while (cur != D_00754C30.v->end) {
        o = *cur;
        st1 = *(unsigned short *)(o + 0x2FE);
        st2 = *(unsigned short *)(o + 0x2FE);
        ok = 0;
        if (st1 >= 0x500) {
            tmp = st2 < 0x600;
            ok = tmp;
        }
        if (ok & 0xFF) {
            if (susp) {
                *(int *)(o + 0x250) = *(int *)(o + 0x250) | 0x8000;
            } else {
                *(int *)(o + 0x250) = *(int *)(o + 0x250) & ~0x8000;
            }
        }
        cur++;
    }
}

/* compiler: sn-2.95.3-136 ; extra keys: none */


__attribute__((section(".text.setScrollFlagScrollLayer")))
void setScrollFlagScrollLayer(int layer, unsigned int id, int on) {
    void **a2;
    char *obj;
    unsigned int w;
    unsigned int bit;

    a2 = D_00754C38.list.v->begin;
    if (a2 != D_00754C38.list.v->end) {
        bit = 0x80000000 >> (id & 0x1F);
        w = (id >> 5) * 4;
        do {
            obj = *a2;
            if (layer == *(unsigned char *)(obj + 0x2FD)) {
                obj = obj + 0x350;
                if (on == 1) {
                    *(unsigned int *)(w + (int)obj) |= bit;
                } else {
                    *(unsigned int *)(w + (int)obj) &= ~bit;
                }
            }
            a2++;
        } while (a2 != D_00754C38.list.v->end);
    }
}

/* compiler: sn-2.95.3-136 ; extra keys: none */


__attribute__((section(".text.func_002E9BA0")))
int func_002E9BA0(char *a0) {
    char *s;
    float v;

    *(int *)(a0 + 0x11C) = *(int *)(a0 + 0x11C) & 0xFEFFFFFF;
    s = *(char **)(a0 + 0x110);
    v = *(float *)(s + 0x144) * 0.01f;
    *(float *)(a0 + 0x2B0) = v;
    *(float *)(a0 + 0x2BC) = *(float *)(s + 0x150) * 0.1f;
    *(float *)(a0 + 0x2B4) = v;
    *(float *)(a0 + 0x2C8) = *(float *)(s + 0x13C) * 1000.0f;
    *(float *)(a0 + 0x2D0) = *(float *)(s + 0x140);
    *(char *)(a0 + 0x2CC) = *(unsigned char *)(s + 0x16C);
    *(char *)(a0 + 0x2CE) = *(unsigned char *)(s + 0x170) + 1;
    D_0061B644 = 0;
    return 1;
}

/* compiler: sn-2.95.3-136 ; extra keys: none */


__attribute__((section(".text.func_001F6C40")))
void func_001F6C40(int unused, int on) {
    if (on != 0) {
        unsigned int v = D_00747A78;
        v = v | 0x80000000;
        v = v | 0x40000000;
        v = v | 0x20000000;
        v = v | 0x10000000;
        v = v | 0x00080000;
        v = v | 0x00040000;
        D_00747A78 = v;
    } else {
        unsigned int w = D_00747A78;
        w = w & 0x7FFFFFFF;
        w = w & 0xBFFFFFFF;
        w = w & 0xDFFFFFFF;
        w = w & 0xEFFFFFFF;
        w = w & 0xFFF7FFFF;
        w = w & 0xFFFBFFFF;
        D_00747A78 = w;
    }
}

/* compiler: sn-2.95.3-136 ; extra keys: none */


__attribute__((section(".text.func_00268408")))
int func_00268408(cGameObj *o) {
    int st;
    int a;

    st = o->emNo;
    if (st < 0x20F) {
        return 0;
    }
    if (!(st < 0x211)) {
        if (st != 0x226) {
            return 0;
        }
    }
    a = o->groundKind;
    if (a != 1 && a != 9) {
        return 0;
    }
    if (D_00747A50 != 0x700) {
        return 0;
    }
    if (0.0f < *(float *)((char *)o + 0x1744)) {
        return 0;
    }
    o->stepArg = 0;
    o->mode = 0;
    o->step = 0;
    o->phase = 0x86;
    return 1;
}
