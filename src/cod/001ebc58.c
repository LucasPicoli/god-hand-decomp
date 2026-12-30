/* sn-2.95.3-136 matched TU. */
#include "godhand/DogRace.h"
#include "godhand/cOm71Slots.h"

/* Trip each dog (cOm71_SetMotionKokeru) once its z is below stats.unk14; 0 means it never
 * trips, and a dog with no object counts as the origin. */
__attribute__((section(".text.func_001EBC58")))
void func_001EBC58(DogRace *self)
{
    int i;

    for (i = 0; i < DOGRACE_DOG_NUM; i++) {
        DogRaceDog *dog = &self->dog[i];
        DogRaceStats st = dog->stats;

        if (st.unk14 != 0.0f && DogRaceDog_ckFlag(dog, 3) == 0) {
            cVec pos;

            CVEC_ZERO(pos);
            DogRaceDog_getPos(dog, &pos);
            {
                /* retail copies the whole record a second time (0x1EBD60..0x1EBDA4) */
                DogRaceStats now = dog->stats;

                if (now.unk14 > pos.z) {
                    cOm71_SetMotionKokeru(dog->obj);
                    dog->flags |= DOGRACE_DOG_F_TRIPPED;
                }
            }
        }
    }
}
