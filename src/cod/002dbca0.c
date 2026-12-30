/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamera.h"
#include "godhand/pl00Fn.h"
#include "godhand/cGameObjFn.h"
#include "godhand/player.h"
#include "godhand/cEmManage.h"

__attribute__((section(".text.func_002DBCA0")))
void func_002DBCA0(void *arg)
{
    char *s1;
    pl00 *r;
    cEmManage *g;

    s1 = (char *) arg;
    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    r->held = (cGameObj *)s1; /* (cGameObj *): s1 is a char * here */
                    r->base.mode = 0;
                    r->base.step = 0;
                    r->base.stepArg = 0;
                    r->base.phase = 0x11;
                    r->unk648 = 0x14;
                    pl00_clearMotionCam(r, 0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC2F0")))
void func_002DC2F0(void *arg)
{
    char *s1;
    pl00 *r;
    cEmManage *g;

    s1 = (char *) arg;
    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    r->base.mode = 0;
                    r->base.phase = 0x17;
                    r->base.step = 0;
                    r->base.stepArg = 0;
                    Turn_dest(&r->base.pos->x, r->base.rot.y,
                              *((void **) (s1 + 0xF0)), 3.14159274f);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC420")))
void func_002DC420(void *arg)
{
    char *s0;
    pl00 *r;
    cEmManage *g;

    s0 = (char *) arg;
    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0[0x2F4] = 0;
                    s0[0x2F7] = 0;
                    s0[0x2F5] = 0x5D;
                    s0[0x2F6] = 2;
                    func_00129718(r, s0, 0x16);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC548")))
void func_002DC548(void *arg)
{
    char *s0;
    pl00 *r;
    cEmManage *g;

    s0 = (char *) arg;
    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0[0x2F6] = 0;
                    s0[0x2F7] = 0;
                    s0[0x2F4] = 1;
                    s0[0x2F5] = 0x1C;
                    func_00129718(r, s0, 0x27);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC898")))
void func_002DC898(void *arg)
{
    char *s1;
    pl00 *r;
    cEmManage *g;

    s1 = (char *) arg;
    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    r->unk694 = (struct cEm00 *)s1; /* (struct cEm00 *): s1 is a char * here */
                    r->base.phase = 0x44;
                    r->base.mode = 0;
                    r->base.step = 0;
                    r->base.stepArg = 0;
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DD270")))
void func_002DD270(void *arg)
{
    char *s1;
    pl00 *r;
    cEmManage *g;

    s1 = (char *) arg;
    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s1 == 0) {
        return;
    }
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    r->held = (cGameObj *)s1; /* (cGameObj *): s1 is a char * here */
                    r->unk648 = 0x14;
                    func_00129718(r, s1, 0x1C);
                }
            }
        }
    }
}
