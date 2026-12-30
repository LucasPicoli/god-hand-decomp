/* sn-2.95.3-136 matched TU. */
#include "godhand/player.h"
#include "godhand/cEmManage.h"
#include "godhand/cActionButton.h"

extern void func_002DBA88();
extern void func_002DBCA0();
extern void func_002DBB90();
extern void func_002DBF20();
extern void func_002DC2F0();
extern void func_002DC420();
extern void func_002DC548();
extern void func_002DC670();

__attribute__((section(".text.SetActionKickBomb")))
void SetActionKickBomb(void)
{
    pl00 *r;
    cEmManage *g;

    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    cActionButton_set(&D_00568288, 0xB, 0x3, 0, func_002DBA88, 0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.SetActionStamp")))
void SetActionStamp(void *arg)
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
                    /* (int): the callee takes the address as an int */
                    cActionButton_set(&D_00568288, 0xA, 0x4, 0, func_002DBCA0, (int)s0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DBB08")))
void func_002DBB08(void)
{
    pl00 *r;
    cEmManage *g;

    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    cActionButton_set(&D_00568288, 0xB, 0x4, 0, func_002DBB90, 0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DBE98")))
void func_002DBE98(void)
{
    pl00 *r;
    cEmManage *g;

    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    cActionButton_set(&D_00568288, 0x7, 0x6, 0, func_002DBF20, 0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC260")))
void func_002DC260(void *arg)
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
                    /* (int): the callee takes the address as an int */
                    cActionButton_set(&D_00568288, 0xB, 0xC, 0, func_002DC2F0, (int)s0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC390")))
void func_002DC390(void *arg)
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
                    /* (int): the callee takes the address as an int */
                    cActionButton_set(&D_00568288, 0xB, 0x21, 0, func_002DC420, (int)s0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC4B8")))
void func_002DC4B8(void *arg)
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
                    /* (int): the callee takes the address as an int */
                    cActionButton_set(&D_00568288, 0xB, 0xC, 0, func_002DC548, (int)s0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC5E0")))
void func_002DC5E0(void *arg)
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
                    /* (int): the callee takes the address as an int */
                    cActionButton_set(&D_00568288, 0xB, 0xC, 0, func_002DC670, (int)s0, 0);
                }
            }
        }
    }
}
