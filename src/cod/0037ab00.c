/* sn-2.95.3-136: func_0037AB00, state hook for the actor's sound slot at +0x12C (loop flag / replay event). */
#include "godhand/SndSlot.h"

typedef struct {
    char pad0[0xC];
    int snd;                 /* 0x0C the sequence's id */
    char pad10[0x25 - 0x10];
    signed char state;       /* 0x25 */
    char pad26[0x12C - 0x26];
    SndSsqParam slot;        /* 0x12C */
} SndActor;

__attribute__((section(".text.func_0037AB00")))
void func_0037AB00(SndActor *a)
{
    SndSsqParam *s = &a->slot;

    switch (a->state) {
    case 3:
        if (a->snd != 0 && GetSoundEntryStatus_375EF8(a->snd) != 0) {
            s->paraChg = 1;
            BuildSoundEventCd0_375CD0(a->snd, s);
        }
        break;
    case 10:
        if (s->unk26 == -1)
            s->flags |= 1;
        else
            s->flags &= ~1;
        break;
    }
}
