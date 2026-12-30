/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00Fn.h"
#include "godhand/player.h"
#include "godhand/cEmManage.h"
#include "godhand/cActionButton.h"

extern void func_002DBE08(void);
extern void func_002DC078(void);
extern void func_002DC1D0(void);

__attribute__((section(".text.func_002DBA88")))
void func_002DBA88(void)
{
    pl00 *s0;
    cEmManage *g;

    s0 = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s0->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(s0) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0->base.stepArg = 0;
                    s0->base.mode = 0;
                    s0->base.step = 0;
                    s0->base.phase = 0x12;
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DBB90")))
void func_002DBB90(void)
{
    pl00 *s0;
    cEmManage *g;

    s0 = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s0->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(s0) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0->base.stepArg = 0;
                    s0->base.mode = 0;
                    s0->base.step = 0;
                    s0->base.phase = 0x13;
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DCA58")))
void func_002DCA58(void)
{
    pl00 *s0;
    cEmManage *g;

    s0 = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s0->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(s0) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0->base.stepArg = 0;
                    s0->base.mode = 0;
                    s0->base.step = 0;
                    s0->base.phase = 0x31;
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DCCD0")))
void func_002DCCD0(void)
{
    pl00 *s0;
    cEmManage *g;

    s0 = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s0->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(s0) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0->base.stepArg = 0;
                    s0->base.mode = 0;
                    s0->base.step = 0;
                    s0->base.phase = 0x32;
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DBE08")))
void func_002DBE08(void)
{
    pl00 *s0;
    cEmManage *g;

    s0 = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s0->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(s0) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0->base.mode = 0;
                    s0->base.step = 0;
                    s0->base.stepArg = 0;
                    s0->base.phase = 0x2D;
                    pl00_clearMotionCam(s0, 0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DBF20")))
void func_002DBF20(void)
{
    pl00 *s0;
    cEmManage *g;

    s0 = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s0->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(s0) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0->base.mode = 0;
                    s0->base.step = 0;
                    s0->base.stepArg = 0;
                    s0->base.phase = 0x2E;
                    pl00_clearMotionCam(s0, 0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC078")))
void func_002DC078(void)
{
    pl00 *s0;
    cEmManage *g;

    s0 = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s0->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(s0) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0->base.mode = 0;
                    s0->base.step = 0;
                    s0->base.stepArg = 0;
                    s0->base.phase = 0x2F;
                    pl00_clearMotionCam(s0, 0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC1D0")))
void func_002DC1D0(void)
{
    pl00 *s0;
    cEmManage *g;

    s0 = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s0->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(s0) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    s0->base.mode = 0;
                    s0->base.step = 0;
                    s0->base.stepArg = 0;
                    s0->base.phase = 0x30;
                    pl00_clearMotionCam(s0, 0, 0);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DBD40")))
void func_002DBD40(void *arg)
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
                    if (func_002DB7E0(s0) != 0) {
                        cActionButton_set(&D_00568288, 0x8, 0x6, 0, func_002DBE08, 0, 0);
                    } else {
                        cActionButton_set(&D_00568288, 0x7, 0x6, 0, func_002DBE08, 0, 0);
                    }
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DBFB0")))
void func_002DBFB0(void *arg)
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
                    if (func_002DB7E0(s0) != 0) {
                        cActionButton_set(&D_00568288, 0x8, 0x17, 0, func_002DC078, 0, 0);
                    } else {
                        cActionButton_set(&D_00568288, 0x7, 0x17, 0, func_002DC078, 0, 0);
                    }
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC108")))
void func_002DC108(void *arg)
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
                    if (func_002DB7E0(s0) != 0) {
                        cActionButton_set(&D_00568288, 0x8, 0x7, 0, func_002DC1D0, 0, 0);
                    } else {
                        cActionButton_set(&D_00568288, 0x7, 0x7, 0, func_002DC1D0, 0, 0);
                    }
                }
            }
        }
    }
}
