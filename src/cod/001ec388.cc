/* sn-2.95.3-136 matched TU. */
/* SN C++: as plain C with CVEC_ZERO on a cVec pos[2], 100 instructions for 109. */
extern "C" {

#include "godhand/DogRace.h"
#include "godhand/cOm71.h"

}

#include "godhand/cVecCtor.h"

extern "C" {

/* The n-th of the five dogs sorted by the z of their position, smallest first; 0 when n is 5 or
 * more. */
__attribute__((section(".text.func_001EC388")))
DogRaceDog *func_001EC388(DogRace *self, unsigned char n)
{
    DogRaceDog *sorted[DOGRACE_DOG_NUM];

    if (n >= DOGRACE_DOG_NUM) {
        return 0;
    }
    for (int i = 0; i < DOGRACE_DOG_NUM; i++) {
        sorted[i] = &self->dog[i];
    }
    for (int i = 0; i < DOGRACE_DOG_NUM - 1; i++) {
        for (int j = i + 1; j < DOGRACE_DOG_NUM; j++) {
            cVecCtor pos[2];

            DogRaceDog_getPos(sorted[i], &pos[0]);
            DogRaceDog_getPos(sorted[j], &pos[1]);
            if (pos[0].z > pos[1].z) {
                DogRaceDog *t = sorted[i];

                sorted[i] = sorted[j];
                sorted[j] = t;
            }
        }
    }
    return sorted[n];
}

}
