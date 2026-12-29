/* sn-2.95.3-136 matched TU. */
#include "godhand/seqNode.h"

#define SNDGRP_ENTRIES   2              /* sound entries per group */

typedef struct SoundGroupEnt {          /* D_0044CCC0 rows: 2 entries per group, 0xC each */
    unsigned short f0, f2, f4, f6, f8, fA;
} SoundGroupEnt;

typedef struct SoundOwner {
    char unk000[0x130];
    int group;                          /* 0x130 sound group loaded now */
} SoundOwner;

extern SoundGroupEnt D_0044CCC0[][SNDGRP_ENTRIES];
extern int D_0044CE40[SNDGRP_ENTRIES];

/* Load a sound group: copy each of the group's two entries to a stack record, add its mask word and store it into the sound table; stop at the first failure, else remember the group. */
__attribute__((section(".text.cSnd_loadSoundGroup")))
void cSnd_loadSoundGroup(SoundOwner *self, int group)
{
    SndCore rec;
    int i;
    SoundGroupEnt *src;
    int *mask;
    if (self->group == group) {
        return;
    }
    src = D_0044CCC0[group];
    mask = D_0044CE40;
    for (i = 0; i < SNDGRP_ENTRIES; i++, mask++, src++) {
        rec.used = src->f0;
        rec.unk02 = src->f2;
        rec.volL = src->f4;
        rec.volR = src->f6;
        rec.unk08 = src->f8;
        rec.unk0A = src->fA;
        rec.effEnd = *mask;
        if (StoreSoundEntry_3749D8(i, &rec) == -1) {
            return;
        }
    }
    self->group = group;
}
