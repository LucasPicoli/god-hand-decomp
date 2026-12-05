/* sn-2.95.3-136 matched TU. */
#include "godhand/DogRace.h"
#include "godhand/cOm71.h"

/* No header declares it yet: 48 units declare it locally, 26 returning void
 * and 22 float (retail SetMotionStep__FP8cObjBasef); this is the definition's
 * form (00147c40.c). */
extern void SetMotionStep(void *obj, float speed);

/* Count the start delay down; nonzero once it has run out. unsigned char, as
 * retail masks the result (andi 0xFF at 0x1EBBC0); int is 1 instruction short
 * (54 for 55). */
static __inline__ unsigned char DogRaceDog_startWait(DogRaceDog *dog)
{
    if (dog->stats.grade != 0) {
        dog->stats.grade--;
        return 0;
    }
    return 1;
}

/* Start the dogs: each one not yet running counts its start delay down
 * (stats.grade), and when it runs out the dog is marked running and its
 * object runs at the dog's speed. */
__attribute__((section(".text.DogRace_startDogs")))
void DogRace_startDogs(DogRace *self)
{
    int i;

    for (i = 0; i < DOGRACE_DOG_NUM; i++) {
        DogRaceDog *dog = &self->dog[i];
        long flags = (unsigned int)dog->flags;  /* retail reads the word as unsigned
                                                 * and shifts (lwu, dsra, andi at 0x1EBB90);
                                                 * flags & DOGRACE_DOG_F_RUNNING is 1
                                                 * instruction short (54 for 55) */

        if ((flags >> 1 & 1) == 0 && DogRaceDog_startWait(dog)) {
            DogRaceStats stats = dog->stats;    /* retail copies the record with ldl/ldr
                                                 * (0x1EBBCC-0x1EBC10) and reads speed from
                                                 * the copy; dog->stats.speed is 18
                                                 * instructions short (37 for 55) */
            float speed;

            dog->flags |= DOGRACE_DOG_F_RUNNING;
            cOm71_SetMotionRun(dog->obj);
            speed = stats.speed;                /* loaded before dog->obj, as retail (lwc1 $f12,
                                                 * then lw $a0 in the delay slot);
                                                 * SetMotionStep(dog->obj, stats.speed) is the
                                                 * same size (55), 4 instructions differ */
            SetMotionStep(dog->obj, speed);
        }
    }
}
