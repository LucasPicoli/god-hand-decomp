/* sn-2.95.3-136 matched TU. */
#include "godhand/DogRace.h"
#include "godhand/motion.h"

#define DOGRACE_CHANGE_MARGIN -30.0f    /* added to stats.changeZ */

/* Once a dog's z is at or below stats.changeZ - 30, set its motion step to stats.changeStep,
 * once. */
__attribute__((section(".text.func_001EBA20")))
void func_001EBA20(DogRace *self)
{
    int i;

    for (i = 0; i < DOGRACE_DOG_NUM; i++) {
        DogRaceDog *dog = &self->dog[i];

        if (DogRaceDog_ckFlag(dog, 2) == 0) {
            DogRaceStats st = dog->stats;
            float z = st.changeZ + DOGRACE_CHANGE_MARGIN;
            cVec pos;

            CVEC_ZERO(pos);
            DogRaceDog_getPos(dog, &pos);
            if (pos.z <= z) {
                SetMotionStep(dog->obj, st.changeStep);
                dog->flags |= DOGRACE_DOG_F_CHANGED;
            }
        }
    }
}
