/* sn-2.95.3-136: func_001AD5C8, two-phase gimmick move: on a trigger start the rise or the slide with its sound,
 * then run the move and reset the phase bytes when it ends. */
#include "godhand/cOmBase.h"
#include "godhand/cOmSub.h"
#include "godhand/cSnd.h"

#define GIMMICK_START_SE  0x82
#define GIMMICK_END_SE    0x83
#define GIMMICK_MOVING    0x100         /* flags2 bit set while the move runs */

/* A gimmick that rises or slides once when triggered. */
typedef struct cOmGimmickMove {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    int slide;                          /* 0x600 0 rises, otherwise slides */
    char unk604[0x60D - 0x604];
    unsigned char triggered;            /* 0x60D set by the trigger, cleared when the move ends */
    unsigned char moving;               /* 0x60E */
    char unk60F[0x630 - 0x60F];
    cOmSub move;                        /* 0x630 */
    char unk770[0x790 - 0x770];
    float dist;                         /* 0x790 how far it rises or slides */
} cOmGimmickMove;

typedef char cOmGimmickMove_dist_check[(int)&((cOmGimmickMove *)0)->dist == 0x790 ? 1 : -1];

extern void cOmSub_initMove3_y(char *mv, unsigned char *p, int a2, void *a3, float f12, float f13, float f14);
extern void cOmSub_setVibration(void *mv, int a1, int a2, float f12, float f13, float f14);

static inline cOmBase *getPart(cOmGimmickMove *self, int i)
{
    int frame[3];

    return cOmBase_childAt(&self->base, frame, i);
}

static inline void movePart(cOmGimmickMove *self)
{
    float v[4];
    float z;

    v[0] = 0.0f;
    v[1] = self->dist;
    v[2] = 0.0f;
    v[3] = 1.0f;
    z = v[0];
    /* casts: cOmBase starts with cObj's fields, and the four floats are a cVec */
    cOmSub_initMove1_pos(&self->move, (struct cObj *)self, -1, 0x3C, (cVec *)v, 0.2f, z);
    cOmSub_setVibration(&self->move, 0, 5, z, 1.0f, 2.0f);
}

static inline void resetPart(cOmGimmickMove *self)
{
    self->base.mode = 0;
    self->base.phase = 0;
    self->base.step = 0;
    self->base.stepArg = 0;
}

__attribute__((section(".text.func_001AD5C8")))
void func_001AD5C8(cOmGimmickMove *self)
{
    switch (self->base.phase) {
    case 0:
        if (self->triggered == 0) {
            resetPart(self);
            break;
        }
        self->moving = 1;
        if (self->slide == 0) {
            /* casts: initMove3_y takes both records as bytes */
            cOmSub_initMove3_y((char *)&self->move, (unsigned char *)self, -1, &D_00747B00, -0.02f,
                               -self->dist, 0.2f);
        } else {
            movePart(self);
        }
        self->base.flags2 |= GIMMICK_MOVING;
        if (getPart(self, 1))
            getPart(self, 1)->rot.y = 0.0f;
        if (getPart(self, 2))
            getPart(self, 2)->rot.y = 0.0f;
        self->base.step = 0;
        self->base.stepArg = 0;
        self->base.phase = 1;
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, GIMMICK_START_SE, (cObj *)self, 0, 0, 0, 0);
        /* fall through: the move starts this frame */
    case 1:
        if (cOmSub_move(&self->move))
            return;
        self->triggered = 0;
        self->moving = 0;
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, GIMMICK_END_SE, (cObj *)self, 0, 0, 0, 0);
        resetPart(self);
        break;
    }
}
