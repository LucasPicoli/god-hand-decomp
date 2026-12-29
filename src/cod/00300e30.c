#include "godhand/espSys.h"
#include "godhand/rand.h"

extern int func_0031D098(void *p);
extern void func_00300EF8(
    EspAnim *node, espEmitter *self, espSpawn *rec, cVec *req,
    int t0, cGameObj *owner, int t2, int t3,
    int s0, int s1, int s2, int s3, int s4);

__attribute__((section(".text.func_00300E30")))
void func_00300E30(espEmitter *self, EspAnim *node)
{
    int rnd;
    unsigned int span;
    unsigned short whole;

    if (self->rec->unk28E != 0) {
        rnd = func_0031D098(&self->seed);
        self->seed = rnd;
    } else {
        rnd = irand();
        self->seed = rnd;
    }
    whole = self->life;
    span = 0;
    if (whole != 0) {
        float f;
        int cut;

        f = self->age;
        cut = (int)f;
        span = (whole - cut) & 0xFFFF;
        if (span == 0)
            span = 1;
    }
    func_00300EF8(node, self, self->rec, &self->emitPos, self->unk18E, self->owner, self->unk10C,
                  self->unk110, self->flags2, self->unk18C, self->flags, self->seed, span);
}
