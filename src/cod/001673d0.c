/* sn-2.95.3-136 matched TU. */

#include "godhand/cSubScrOption.h"
#include "godhand/cIDManager.h"
#include "godhand/cOmBase.h"
#include "godhand/vu0.h"
#include "godhand/cDamageManage.h"
#include "godhand/globals.h"
#include "godhand/scrollLayer.h"
#include "godhand/Slot1.h"
#include "godhand/cIDBase.h"

extern void cIDBase_resetAnim(void *self);
extern void cOmDoor_setObjCollision(void *self);

/* sn-2.95.3-136 */

/* Show or hide the four scroll layers of a slot machine mark; showing also sets the mark's flag word (bit 15 start lit, bit 14 on). */
__attribute__((section(".text.Slot1_setMarkLayersAt46C")))
void Slot1_setMarkLayersAt46C(Slot1 *self, int show, int startLit)
{
    self->markFlag[4] = 0;
    if (startLit) {
        self->markFlag[4] = SLOT1_MARK_ARMED;
    }
    if (show) {
        self->markFlag[4] = self->markFlag[4] | SLOT1_MARK_ON;
        displayScrollLayer(self->layer[0xC], 1);
        displayScrollLayer(self->layer[0x1F], 1);
        displayScrollLayer(self->layer[0x1B], 1);
        displayScrollLayer(self->layer[0x1C], 1);
    } else {
        displayScrollLayer(self->layer[0xC], 0);
        displayScrollLayer(self->layer[0x1F], 0);
        displayScrollLayer(self->layer[0x1B], 0);
        displayScrollLayer(self->layer[0x1C], 0);
    }
}

/* sn-2.95.3-136 */

/* Slot1 blink step, once a frame: while armed (bit 15), count 8 frames, then flip the shown bit
 * (14) and show or hide the four mark layers. */
#define BLINK_COUNT    0x3FFF
#define BLINK_DELAY    8

__attribute__((section(".text.Slot1_blinkMarksAt4A6")))
void Slot1_blinkMarksAt4A6(Slot1 *self)
{
    unsigned short *blink = &self->markFlag[5];
    unsigned int v = *blink;
    unsigned short w;
    if (v & SLOT1_MARK_ARMED) {
        v = v + 1;
        *blink = v;
        if ((v & BLINK_COUNT) >= BLINK_DELAY) {
            w = (~v & SLOT1_MARK_ON) | SLOT1_MARK_ARMED;
            *blink = w;
            if (w & SLOT1_MARK_ON) {
                displayScrollLayer(self->layer[0xC], 1);
                displayScrollLayer(self->layer[0x1F], 1);
                displayScrollLayer(self->layer[0x1D], 1);
                displayScrollLayer(self->layer[0x1E], 0);
            } else {
                displayScrollLayer(self->layer[0xC], 0);
                displayScrollLayer(self->layer[0x1F], 0);
                displayScrollLayer(self->layer[0x1D], 0);
                displayScrollLayer(self->layer[0x1E], 1);
            }
        }
    }
}

/* sn-2.95.3-136 */

/* The open method of cSubScrOptionT (vtable D_0041FBE8, slot +0x14): keeps the GameWork flags, loads "idsubscroptionT" if it is not loaded yet, then, once it is loaded, sets the ID data and the first animation and message of both displays; caches the 0x10 entries and clears the row and the byte after it. */
#define IDOBJ_KIND      0x1B

__attribute__((section(".text.IdDispObj_constructKind1B")))
void IdDispObj_constructKind1B(cSubScrOptionT *self)
{
    unsigned short i;
    Obj0000_Set_Fields_68_6C_From_D_007474A0_1615D0(&self->obj);
    if (func_00161500(&self->obj, D_0041FBA0) != 0) {
        cIDManager_setIDData(*D_003C2384, IDOBJ_KIND, self->obj.resHandle);
        cIDBase_initialize(&self->obj.base, IDOBJ_KIND, 0);
        cIDBase_resetAnim(self);
        cIDBase_setPackedMessData(&self->obj.base, IDOBJ_KIND, 2);
        cIDBase_initialize(&self->sub, IDOBJ_KIND, 1);
        cIDBase_resetAnim(&self->sub);
        self->obj.state = 0;
        self->obj.result = 5;
        self->obj.step = 0;
        self->obj.unk5C = 0;
        self->obj.unk5D = 0;
    }
    for (i = 0; i < SUBSCR_OPTIONT_ENT_NUM; i++) {
        self->ent[i] = cIDBase_getIDWork(&self->obj.base, i);
    }
    self->row = 0;
    self->unk111 = 0;
}

/* sn-2.95.3-136 */

/* Set up the door-like object: 1 life, a hit cylinder through the damage manager, the collision box copied from the
 * stack record, solid collision and the hit sub-record. */
#define OBJ_LIFE      1
#define OBJ_SOLID_ID  7                 /* value of the solid-collision byte */

/* The object past cOmBase: damage unit, collision box, solid byte and hit record. */
typedef struct DoorLikeObj {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    void *damage;                       /* 0x600 */
    char unk604[0xC];
    cVec box;                           /* 0x610 collision box size, xyz */
    char unk620[4];
    unsigned char solid;                /* 0x624 */
    char unk625[3];
    void *hitRec;                       /* 0x628 */
    char unk62C[0x24];
    char hitRecData[0x20];              /* 0x650 */
} DoorLikeObj;

__attribute__((section(".text.DoorBox_initWithBoxD")))
int DoorBox_initWithBoxD(DoorLikeObj *self) {
    float f[16];
    float *t;
    float *m;
    float *nv;
    void *slot;
    char *rec;
    float one, ca, cb, cc;

    func_001B6FB8(&self->base);
    one = 1.0f;
    ca = 1.5f;
    cb = 3.1f;
    cc = 0.2f;
    t = &f[4];
    m = &f[8];
    f[0] = ca;
    f[4] = ca;
    f[1] = cb;
    f[2] = cc;
    f[6] = cc;
    f[5] = cb;
    f[3] = one;
    t[3] = one;
    f[9] = 0.0f;
    f[10] = 0.0f;
    f[8] = -f[0] * 0.5f;
    m[3] = one;
    slot = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 2);
    self->damage = slot;
    if (slot != 0) {
        nv = &f[12];
        f[12] = 0.0f;
        f[13] = 0.0f;
        f[14] = 0.0f;
        nv[3] = one;
        func_001FD9D8(slot, (const struct cMatrix *)self->base.mtx, (const cVec *)m, (const cVec *)nv, (const cVec *)t);
    }
    self->base.hpMax = OBJ_LIFE;
    self->base.hp = OBJ_LIFE;
    cVec_copy3(&self->box, (cVec *)f);
    cOmDoor_setObjCollision(self);
    self->hitRec = self->hitRecData;
    self->solid = OBJ_SOLID_ID;
    func_001BBF68(self);
    return 1;
}
