/* sn-2.95.3-136 matched TU. */
/* func_00283C70, the static initializer (priority 0xFFFF) of the four cloth
 * spheres at D_00585660. func_00283968 stores the table in CLOTH_INFO.spheres (0x283A0C) and 0
 * in atNum (0x283A3C). */
extern "C" {
#include "godhand/clothInit.h"
}

extern "C" void func_00283C70(int on, int id) __attribute__((section(".text.func_00283C70")));

/* Fill the four spheres when id is 0xFFFF and on is not 0: bone 2 to bone 2, on the second bone's
 * point, radius 0.3, two at y 0.1 then two at y 0, x -0.08 and 0.08 in turn.
 * As one array assignment the compiler clears each record (the memset calls) and counts the
 * records still to come: that count is 2 at the second record, whose bones are stored from it
 * ($s2, li 0x283D20, sb 0x283D58 and 0x283D60). With the records set one by one
 * (cloth.h's CLOTH_SPHERE_SET), 125 for 122 instructions. */
extern "C" void func_00283C70(int on, int id)
{
    if (id != 0xFFFF || on == 0)
        return;
    /* the cast: the table as records with constructed points (clothInit.h) */
    *(ClothSphereInit (*)[4])D_00585660 = (ClothSphereInit[4]){
        { 0, 2, 2, 1.0f, 0.3f, 0, cVecCtor(-0.08f, 0.1f, 0.055f),
          cVecCtor(-0.08f, 0.1f, 0.055f) },
        { 0, 2, 2, 1.0f, 0.3f, 0, cVecCtor(0.08f, 0.1f, 0.055f),
          cVecCtor(0.08f, 0.1f, 0.055f) },
        { 0, 2, 2, 1.0f, 0.3f, 0, cVecCtor(-0.08f, 0.0f, 0.055f),
          cVecCtor(-0.08f, 0.0f, 0.055f) },
        { 0, 2, 2, 1.0f, 0.3f, 0, cVecCtor(0.08f, 0.0f, 0.055f),
          cVecCtor(0.08f, 0.0f, 0.055f) },
    };
}
