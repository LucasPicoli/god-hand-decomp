#include "godhand/cCollisionSolid.h"
#include "godhand/cModel.h"
#include "godhand/cOmbb.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cCamera.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cModelFn.h"
#include "godhand/player.h"
#include "godhand/cEmManage.h"
#include "godhand/cActionButton.h"

/* sn-2.95.3-136 matched TU. */

extern void func_002DCA58(void);
extern void func_002DC898(void *arg);

/* sn-2.95.3-136 matched TU. */

static inline int GetLayerObj(char *a0, int *frame, int idx)
{
    int b;

    *frame = b = *(unsigned char *)(a0 + 0x2B4);
    if (idx >= 0 && idx < b) {
        return *(int *)(*(int *)(a0 + 0x278) + idx * 4);
    }
    return 0;
}

/* The bomb's position: its first child's, or its own when it has none. */
__attribute__((section(".text.func_001B8720")))
cVec *func_001B8720(cOmbb *self)
{
    int frame[4];
    cOmBase *e;

    e = cOmBase_childAt(&self->base, frame, 0);
    if (e == 0) {
        return self->base.pos;
    }
    return e->pos;
}

/* sn-2.95.3-136 matched TU. */

__attribute__((section(".text.func_0027A0F0")))
int func_0027A0F0(char *a0)
{
    unsigned char frame[0x10];
    int e;

    e = GetLayerObj(a0, (int *)frame, 0);
    if (e != 0) {
        return *(int *)(e + 0xF0);
    }
    return *(int *)(a0 + 0xF0);
}

/* sn-2.95.3-136 matched TU. */



__attribute__((section(".text.func_00279C20")))
void func_00279C20(char *a0)
{
    unsigned char frame[0x10];
    int e;
    int fl;

    e = GetLayerObj(a0, (int *)frame, 0);
    if (e != 0) {
        *(int *)(e + 0x148) = (int)a0;
    }
    *(float *)(a0 + 0x24C) = 1.0f;
    *(int *)(a0 + 0x250) = *(int *)(a0 + 0x250) & 0xFFFFFFEF;
    *(int *)(a0 + 0x1580) = 0;
    cModel_calcParts((cModel *)a0); /* (cModel *): a0 is a char * here, for its raw offsets */
}

/* sn-2.95.3-136 matched TU. */

static inline int GetLayerObj0(char *a0, int *frame)
{
    int b;

    *frame = b = *(unsigned char *)(a0 + 0x2B4);
    if (b != 0) {
        return *(int *)(*(int *)(a0 + 0x278));
    }
    return 0;
}

__attribute__((section(".text.func_0012CA60")))
int func_0012CA60(char *a0)
{
    unsigned char frame[0x10];
    int e;
    float x;

    if (*(int *)(a0 + 0x15F4) & 0x200000) {
        return 1;
    }
    e = GetLayerObj0(a0, (int *)frame);
    if (e == 0) {
        return 0;
    }
    x = *(float *)(*(int *)(a0 + 0xF0) + 4) + 0.8f;
    if (*(float *)(*(int *)(e + 0xF0) + 4) < x) {
        return 1;
    }
    return 0;
}

/* Force the model's draw layer: 0x16 when the first mesh's data count is 2 or
 * more, 0x18 when it is not. */
__attribute__((section(".text.func_0014D7D0")))
void func_0014D7D0(cModel *self)
{
    char frame[0x10];
    cModelNode *node;
    cScrHeader *data;
    int multi;

    node = cModel_getMeshPtr(self, 0);
    *(int *)frame = (int)(data = node->data);
    multi = data->partNum >= 2;
    if (multi) {
        self->layerForce = 0x16;
    } else {
        self->layerForce = 0x18;
    }
}

__attribute__((section(".text.func_002DC670")))
void func_002DC670(void *arg)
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
                    r->base.phase = 0x17;
                    r->base.stepArg = 1;
                    r->base.mode = 0;
                    r->base.step = 0;
                    r->base.rot.y = r->base.rot.y +
                        (Turn_dest(&r->base.pos->x, r->base.rot.y,
                                   *((void **) (s1 + 0xF0)), 3.14159274f) + 3.14159274f);
                    r->base.rot.y = Adjust_theta(r->base.rot.y);
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DD6C0")))
void func_002DD6C0(void *arg)
{
    char *s0;
    pl00 *r;
    cEmManage *g;

    s0 = (char *) arg;
    r = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (s0 == 0) {
        return;
    }
    if (r->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    *((float *) (s0 + 0x54C)) = 30.0f;
                    if (*((float *) (s0 + 0x770)) > 0.0f) {
                        if (*((float *) (s0 + 0x770)) < 10.0f) {
                            *((float *) (s0 + 0x770)) = 10.0f;
                        }
                    }
                    s0[0x2F6] = 0;
                    s0[0x2F7] = 0;
                    s0[0x2F4] = 1;
                    s0[0x2F5] = 0x22;
                    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s0, 0);
                    func_00129718(r, s0, 0x22);
                }
            }
        }
    }
}

#include "godhand/vu0.h"
#include "godhand/capVu0.h"

__attribute__((section(".text.SetActionJumpUp")))
void SetActionJumpUp(void)
{
    float buf[8];
    pl00 *s0;
    cEmManage *g;
    float *p;
    float t;
    float at;

    s0 = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    VU0_SQC2_VF0(buf, 0);
    if (s0->base.hp > 0) {
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(s0) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    /* (cVec *): the first four floats of buf are the position */
                    if (cSceAtManager_findJumpPoint(&D_005FEA60, s0->base.pos, (cVec *)buf,
                                                    buf + 4) != 0) {
                        t = Turn_dest_dir(s0->base.rot.y, buf[4], 3.14159274f);
                        if (t < 0.0f) {
                            at = -t;
                        } else {
                            at = t;
                        }
                        if (at > 1.30899692f) {
                            return;
                        }
                        p = &s0->jumpPos.x;
                        if (p != buf) {
                            s0->jumpPos.x = buf[0];
                            p[1] = buf[1];
                            p[2] = buf[2];
                        }
                        s0->jumpAngle = buf[4];
                        t = 0.0f;
                        cActionButton_set(&D_00568288, 0x4, 0x8, 0, func_002DCA58, 0, 0);
                    }
                }
            }
        }
    }
}

__attribute__((section(".text.func_002DC740")))
void func_002DC740(void *arg)
{
    char *s1;
    char *r;
    cEmManage *g;
    float d;
    float ad;
    float t;
    float at;

    s1 = (char *) arg;
    r = (char *)Getplayer(); /* (char *): r is a char * here, for its raw offsets */
    if (*((short *) (r + 0x54A)) > 0) {
        /* (pl00 *): r is a char * here, for its raw offsets */
        if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698((pl00 *)r) == 0) {
            g = &D_005864F0;
            if (g->slotWait <= 0) {
                if (cEmManage_CkPlCatched(g) == 0) {
                    if (capVu0MagnitudeSqXZ(*((void **) (s1 + 0xF0)),
                                            *((void **) (r + 0xF0))) > 4.0f) {
                        return;
                    }
                    d = *((float *) (*((char **) (r + 0xF0)) + 4)) -
                        *((float *) (*((char **) (s1 + 0xF0)) + 4));
                    if (d < 0.0f) {
                        ad = -d;
                    } else {
                        ad = d;
                    }
                    if (ad > 0.5f) {
                        return;
                    }
                    t = Turn_dest(*((void **) (r + 0xF0)), *((float *) (r + 0x104)),
                                  *((void **) (s1 + 0xF0)), 3.14159274f);
                    if (t < 0.0f) {
                        at = -t;
                    } else {
                        d = t;
                        at = d;
                    }
                    if (at > 0.785398185f) {
                        return;
                    }
                    cActionButton_set(&D_00568288, 0xA, 0x11, 0, func_002DC898, (int) s1, 0);
                }
            }
        }
    }
}
