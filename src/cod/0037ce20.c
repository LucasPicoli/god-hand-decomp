#include "godhand/seqNode.h"

__attribute__((section(".text.SdeVoiceOrderMake")))
void SdeVoiceOrderMake(void)
{
    int i;

    for (i = 0; i < 48; i++) {
        SeqNode *s = &D_0076CF20[i];
        SndVoiceOut *d = &D_0076A9C0[i];
        if (s->flags == 0) {
            d->flags = 0;
            d->w4 = 0;
            d->w8 = 0;
        } else {
            d->flags = s->flags;
            d->b2 = s->cmdFlags;
            d->b3 = s->kind;
            d->w4 = s->owner;
            d->w8 = s->slotId;
            d->hC = s->bank;
            d->hE = s->reqNo;
            d->h10 = s->smpNo;
            d->h12 = s->link;
            d->h14 = s->trkId;
            d->h16 = s->efx;
            d->h18 = s->unk4A;
            d->h1A = s->unk4C;
            d->h1C = s->unk4E;
        }
    }
}
