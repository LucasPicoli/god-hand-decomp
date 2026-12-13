/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/motion.h"
#include "godhand/pl00.h"
#include "godhand/cGameObj.h"
#include "godhand/capVu0.h"

/* L1 w34 parked: 216/225 EXACT, insn delta -1, needs --assembler sn (ps2eeas supplies the mtc1 nop
 * at .L0010E2EC). Residue: flag copy daddu $a0,$v0 (R allocated $v0 here), beqzl for beqz at
 * 0x0010E334 (follows the flag register), mov.s $f12 placement before the func_002A8578 call.
 * Edits this wave: int one = 1 hoisted, extern int pl00_catchTarget, stores 15C4/15B0 first. */
/* func_0010E230 — 0x0010E230, 900 B — sn-2.95.3-136. */

extern void InvokeVirtualAtField214AndForward_124E68(void *a0, float f);
extern int  moveMotion(void *a0);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern void cObjBase_addNullSpeed_Rotation(void *a0, float f);
extern void cObjBase_addNullSpeed(void *a0, float f);
extern void func_0010A438(void *a0);


static __inline__ long InMidRange(unsigned short k, int lo, int hi)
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

__attribute__((section(".text.func_0010E230")))
void func_0010E230(void *a0)
{
    cGameObj *s1 = a0;
    int one = 1;

    *(int *)((char *)s1 + 0x15F4) |= 0x40000;
    if (s1->hp <= 0)
        s1->hp = one;
    switch (s1->step) {
    case 0: {
        char *o;
        int w;


        o = *(char **)((char *)s1 + 0x640);
        *(int *)((char *)s1 + 0x1588) = 0;
        if (o != 0) {
            char *vt;
            int (*fp)();
            char *p;
            float d;
            float lim;

            vt = *(char **)(o + 0x214);
            p = *(char **)((char *)s1 + 0xF0);
            fp = *(int (**)())(vt + 0x6C);
            /* p is the position read as char *; the method returns it untyped. */
            d = capVu0MagnitudeXZ((float *)p, (float *)fp(o + *(short *)(vt + 0x68)));
            d = d - 1.2f;
            lim = 0.5f;
            if (*(unsigned short *)((char *)s1 + 0x5E0) == 0
                && *(unsigned char *)((char *)s1 + 0x61F) != 0)
                lim = 1.0f;
            if (lim < d)
                d = lim;
            if (0.0f < d)
                *(float *)((char *)s1 + 0x1588) = d * 0.2f;
        if (*(char **)((char *)s1 + 0x640) != 0) {
            unsigned short k = *(unsigned short *)(*(char **)((char *)s1 + 0x640) + 0x2FE);
            if (InMidRange(k, 0x200, 0x300) & 0xFF)
                cCoreSave_addGameLevelPoint(&D_00569B70, 0x14);
        }
        }
        pl00_catchTarget(s1, 0);
        *(short *)((char *)s1 + 0x5E0) = 0;
        *(short *)((char *)s1 + 0x5E2) = 0;
        if (*(char *)((char *)s1 + 0x648) > 0)
            *(char *)((char *)s1 + 0x648) = 0x2D;
        Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(a0, (int)(*(float *)((char *)s1 + 0x600) * 8.0f), 2, 0x18, 0, 0xA);
        Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(a0, (int)(*(float *)((char *)s1 + 0x600) * 8.0f), 2, 0x18, 0, 0xA);
        w = *(int *)((char *)s1 + 0x304);
        func_002A8578(s1, *(int *)(w + 0x1AC) + w, *(int *)(w + 0x1B4) + w,
                      3, 0.0f, 0, 0);
        *(float *)((char *)s1 + 0x15C4) = 0.0f;
        *(int *)((char *)s1 + 0x15B0) = 1;
        *(float *)((char *)s1 + 0x15C0) = 1.0f;
        *(int *)((char *)s1 + 0x15B8) = 1;
        *(float *)((char *)s1 + 0x1588) = 0.0f;
        s1->unk568 = 0x32;
        *(char *)((char *)s1 + 0x1603) = 2;
        s1->step = s1->step + 1;
        *(int *)((char *)s1 + 0x15B4) = 0;
    }
    /* fallthrough */
    case 1: {
        char *o;
        float acc;

        if (s1->unk568 != 0) {
            s1->unk568 = *(unsigned short *)((char *)s1 + 0x568) - 1;
            InvokeVirtualAtField214AndForward_124E68(s1, 0.19634954f);
        }
        if ((s1->seqFlags & 0x10) == 0)
            *(char *)((char *)s1 + 0x1603) = 2;
        if (*(int *)((char *)s1 + 0x640) != 0)
            *(char *)((char *)s1 + 0x648) = 0x14;
        if (moveMotion(s1) != 0) {
            pl00_clearMotionCam(s1, 1, 0);
            *(char *)((char *)s1 + 0x2F4) = 0;
            *(char *)((char *)s1 + 0x2F5) = 0;
            *(char *)((char *)s1 + 0x2F6) = 0;
            *(char *)((char *)s1 + 0x2F7) = 0;
        }
        o = *(char **)((char *)s1 + 0x640);
        if (o != 0) {
            char *vt;
            int (*fp)();
            cVec *p;

            vt = *(char **)(o + 0x214);
            p = *(cVec **)((char *)s1 + 0xF0); /* the position pointer at 0xF0 */
            fp = *(int (**)())(vt + 0x6C);
            if (capVu0MagnitudeSqXZ(&p->x, (void *)fp(o + *(short *)(vt + 0x68))) < 1.21f) {
                *(int *)((char *)s1 + 0x330) = 0;
                *(int *)((char *)s1 + 0x338) = 0;
            }
        }
        acc = *(float *)((char *)s1 + 0x1588);
        s1->nullSpeed.z = s1->nullSpeed.z + acc;
        *(float *)((char *)s1 + 0x1588) = acc * 0.9f;
        cObjBase_addNullSpeed_Rotation(s1, 1.0f);
        cObjBase_addNullSpeed(s1, 1.0f);
        break;
    }
    default:
        break;
    }
    func_0010A438(s1);
    if (func_00123938(s1, 1) != 0)
        pl00_clearMotionCam(s1, 1, 0);
}
