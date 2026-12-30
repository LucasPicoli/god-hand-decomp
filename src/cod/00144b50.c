/* sn-2.95.3-136 matched TU. */

#include "godhand/cSnd.h"
#include "godhand/vu0.h"
#include "godhand/cDamageUnit.h"
#include "godhand/globals.h"
#include "godhand/heapArena.h"
#include "godhand/cIDBase.h"
#include "godhand/cIDBaseScreen.h"
#include "godhand/ActorMove.h"

extern void cOmBase_setMeshColorFromLayer(void *a0, int a1, float r, float g, float b);
extern void BlockOwner_dtor(void *self, int flags);
extern void func_00144C90(void *self);

/* Constructor of a collision shape: set its vtable, zero the flags and the four
 * vector slots (0x50, 0x60, 0xD0, 0xF0), record the matrix, mark the shape as
 * following its own matrix (bit 1) unless it's the world matrix D_00747AC0,
 * then set the offset and the rotation. Returns the shape. */
__attribute__((section(".text.cCollisionShape_construct")))
cCollisionShape *cCollisionShape_construct(cCollisionShape *self, const struct cMatrix *mtx,
                                           const cVec *ofs, const cVec *rot) {
    self->vt = D_0044BED0;
    self->flags = 0;
    VU0_SQC2_VF0(self, 0x50);
    VU0_SQC2_VF0(self, 0x60);
    VU0_SQC2_VF0(self, 0xD0);
    VU0_SQC2_VF0(self, 0xF0);
    self->mtx = mtx;
    if (mtx != &D_00747AC0)
        self->flags = self->flags | CCOLLISION_SHAPE_NOT_WORLD;
    else
        self->flags = self->flags & ~CCOLLISION_SHAPE_NOT_WORLD;
    cCollisionShape_setOffsetPos(self, ofs);
    func_002BB298(self, rot);
    return self;
}

/* Reset a message window's script state: flag it (bit 12 of 0x14), run func_002B22E0
 * with the animation id, store the channel byte and clear the work fields, set
 * codeNum and voiceId to -1, run func_002B21F0 with the move number, then clear the
 * four phase bytes at 0xC to 0xF. */
#define ACT_FLAG_RESET  0x1000

extern void func_002B22E0(cMessageWin *self, int arg);

__attribute__((section(".text.ActorMove_resetMotion")))
void ActorMove_resetMotion(cMessageWin *self, unsigned short move, unsigned char mode, int arg) {
    self->flags |= ACT_FLAG_RESET;
    func_002B22E0(self, arg);
    self->channel = mode;
    self->voice = 0;
    self->unk2D = 0;
    self->count = 0;
    self->hold = 0;
    self->cutFirst = 0;
    self->cutLast = 0;
    self->lastFrame = 0;
    self->codeNum = self->voiceId = -1;
    func_002B21F0(self, move);
    self->mode = 0;
    self->state = 0;
    self->sub = 0;
    self->unk0F = 0;
}

/* Start the stun effect: play sound 10 from the global sound object, set the
 * mesh colour to (1, 0, 0), set the state half to 4. For an object with no
 * timer (byte 0x2F4 == 0) raise the blink level by 0.04, capped at 0.3.
 * Finally set flag bit 4 in 0x600. */
typedef struct StunObj {
    char unk000[0x2F4];
    unsigned char timer;                /* 0x2F4 */
    char unk2F5[0x30B];
    unsigned int flags;                 /* 0x600 */
    char unk604[0x40];
    short state;                        /* 0x644 */
    char unk646[0x31E];
    float blink;                        /* 0x964 */
} StunObj;

#define STUN_STATE        4
#define STUN_BLINK_STEP   0.04f
#define STUN_BLINK_MAX    0.3f
#define STUN_FLAG_ACTIVE  0x10

__attribute__((section(".text.StunObj_startStun")))
void StunObj_startStun(StunObj *self) {
    float v;
    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 10, (cObj *)self, 0, 0, 0, 0);
    cOmBase_setMeshColorFromLayer(self, 0, 1.0f, 0.0f, 0.0f);
    self->state = STUN_STATE;
    if (self->timer == 0) {
        v = self->blink + STUN_BLINK_STEP;
        self->blink = v;
        if (STUN_BLINK_MAX <= v)
            self->blink = STUN_BLINK_MAX;
    }
    self->flags |= STUN_FLAG_ACTIVE;
}

/* Deleting destructor: reset the vtable, free the six buffers held at 0x330,
 * 0x334, 0x338, 0x33C, 0x324 and 0x30C, then run the base destructor. */

typedef struct BufOwner {
    char unk000[0xF0];
    void *vt;                           /* 0xF0 */
    char unkF4[0x218];
    void *buf30C;                       /* 0x30C */
    char unk310[0x14];
    void *buf324;                       /* 0x324 */
    char unk328[8];
    void *buf330;                       /* 0x330 */
    void *buf334;                       /* 0x334 */
    void *buf338;                       /* 0x338 */
    void *buf33C;                       /* 0x33C */
} BufOwner;

#define FREE_BUF(p) if ((p) != 0) cHeap_free(cHeap_ownerOf(p), (p))

__attribute__((section(".text.BufOwner_deletingDtor")))
void BufOwner_deletingDtor(BufOwner *self, int flags) {
    self->vt = D_0044E300;
    FREE_BUF(self->buf330);
    FREE_BUF(self->buf334);
    FREE_BUF(self->buf338);
    FREE_BUF(self->buf33C);
    FREE_BUF(self->buf324);
    FREE_BUF(self->buf30C);
    BlockOwner_dtor(self, flags);
}

/* Init the screen: load the five rows (id resource 1, item 5) and the two
 * extra displays (0x19, 0x1A), set both colour words to 0x80808080, cache the
 * rows' entries (func_00144C90), clear phase, step and flags and start the
 * timer at D_003BD70C. */
__attribute__((section(".text.cIDBaseScreen_init")))
void cIDBaseScreen_init(cIDBaseScreen *self) {
    unsigned short i = 0;
    do {
        cIDBase_initialize(&self->row[i].id, 1, 5);
        i = i + 1;
    } while (i < SCR_ROW_NUM);
    cIDBase_initialize(&self->extraA.id, 1, 0x19);
    cIDBase_initialize(&self->extraB.id, 1, 0x1A);
    self->color0 = 0x80808080;
    self->color1 = 0x80808080;
    func_00144C90(self);
    SCR_STORE(short, self->phase, 0);
    SCR_STORE(short, self->step, 0);
    SCR_STORE(unsigned int, self->flags, 0);
    self->timer = D_003BD70C;
}
