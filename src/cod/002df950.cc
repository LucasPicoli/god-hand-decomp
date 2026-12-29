/* sn-2.95.3-136 matched TU. */
/* func_002DF950, the static initializer (priority 0xFFFF) of ten cloth sphere
 * tables, D_0061A9A0 to D_0061B150. As array assignments the compiler counts the records still to
 * come in each table, and bone numbers equal to that count are stored from it: 4 is in $s3, $s7 and
 * $fp (0x2DFA28, 0x2DFA10, 0x2DFA30). With cloth.h's
 * CLOTH_SPHERE_SET, 1109 instructions for 1113. */
extern "C" {
#include "godhand/clothInit.h"
}

extern "C" void func_002DF950(int on, int id) __attribute__((section(".text.func_002DF950")));

extern "C" void func_002DF950(int on, int id)
{
    if (id != 0xFFFF || on == 0)
        return;
    D_0061A9A0 = (ClothSphereInit[2]){
        { 0, 18, 18, 1.0f, 0.24f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
        { 0, 22, 22, 1.0f, 0.24f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
    };
    D_0061AA00 = (ClothSphereInit[4]){
        { 0, 18, 18, 1.0f, 0.11f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
        { 0, 18, 19, 0.33f, 0.11f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
        { 0, 18, 19, 0.66f, 0.11f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
        { 0, 19, 19, 1.0f, 0.11f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
    };
    D_0061AAC0 = (ClothSphereInit[5]){
        { 0, 3, 2, 0.5f, 0.15f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
        { 0, 2, 2, 1.0f, 0.15f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
        { 0, 1, 1, 1.0f, 0.15f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
        { 0, 18, 18, 1.0f, 0.15f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
        { 0, 22, 22, 1.0f, 0.15f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
    };
    D_0061ABB0 = (ClothSphereInit[2]){
        { 0, 3, 2, 0.7f, 0.13f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
        { 0, 2, 2, 0.33f, 0.15f, 0, cVecPoint(0.0f, 0.0f, 0.0f),
          cVecPoint(0.0f, 0.0f, 0.0f) },
    };
    D_0061AC10 = (ClothSphereInit[4]){
        { 0, 4, 4, 1.0f, 0.05f, 0, cVecPoint(0.0f, 0.12f, 0.08f),
          cVecPoint(0.0f, 0.12f, 0.08f) },
        { 0, 4, 4, 1.0f, 0.06f, 0, cVecPoint(0.0f, 0.08f, 0.08f),
          cVecPoint(0.0f, 0.08f, 0.08f) },
        { 0, 4, 4, 1.0f, 0.055f, 0, cVecPoint(0.0f, 0.03f, 0.08f),
          cVecPoint(0.0f, 0.03f, 0.08f) },
        { 0, 4, 4, 1.0f, 0.08f, 0, cVecPoint(0.0f, 0.06f, 0.04f),
          cVecPoint(0.0f, 0.06f, 0.04f) },
    };
    D_0061ACD0 = (ClothSphereInit[4]){
        { 0, 4, 4, 1.0f, 0.05f, 0, cVecPoint(0.0f, 0.12f, 0.08f),
          cVecPoint(0.0f, 0.12f, 0.08f) },
        { 0, 4, 4, 1.0f, 0.06f, 0, cVecPoint(0.0f, 0.08f, 0.08f),
          cVecPoint(0.0f, 0.08f, 0.08f) },
        { 0, 4, 4, 1.0f, 0.055f, 0, cVecPoint(0.0f, 0.03f, 0.08f),
          cVecPoint(0.0f, 0.03f, 0.08f) },
        { 0, 4, 4, 1.0f, 0.08f, 0, cVecPoint(0.0f, 0.06f, 0.04f),
          cVecPoint(0.0f, 0.06f, 0.04f) },
    };
    D_0061AD90 = (ClothSphereInit[8]){
        { 0, 4, 4, 1.0f, 0.1f, 0, cVecPoint(0.0f, 0.1f, 0.1f),
          cVecPoint(0.0f, 0.01f, 0.01f) },
        { 0, 3, 3, 1.0f, 0.1f, 0, cVecPoint(0.0f, 0.1f, 0.04f),
          cVecPoint(0.0f, 0.1f, 0.04f) },
        { 0, 3, 3, 1.0f, 0.1f, 0, cVecPoint(0.0f, 0.0f, 0.01f),
          cVecPoint(0.0f, 0.0f, 0.01f) },
        { 0, 2, 2, 1.0f, 0.19f, 0, cVecPoint(0.0f, 0.03f, 0.02f),
          cVecPoint(0.0f, 0.03f, 0.02f) },
        { 0, 5, 5, 1.0f, 0.18f, 0, cVecPoint(0.0f, -0.01f, 0.01f),
          cVecPoint(0.0f, -0.01f, 0.01f) },
        { 0, 11, 11, 1.0f, 0.18f, 0, cVecPoint(0.0f, -0.01f, 0.01f),
          cVecPoint(0.0f, -0.01f, 0.01f) },
        { 0, 6, 6, 1.0f, 0.13f, 0, cVecPoint(0.0f, -0.03f, 0.03f),
          cVecPoint(0.0f, -0.03f, 0.03f) },
        { 0, 12, 12, 1.0f, 0.13f, 0, cVecPoint(0.0f, -0.03f, 0.03f),
          cVecPoint(0.0f, -0.03f, 0.03f) },
    };
    D_0061AF10 = (ClothSphereInit[6]){
        { 0, 4, 4, 1.0f, 0.075f, 0, cVecPoint(0.0f, 0.06f, 0.02f),
          cVecPoint(0.0f, 0.06f, 0.02f) },
        { 0, 4, 4, 1.0f, 0.075f, 0, cVecPoint(0.0f, 0.02f, 0.02f),
          cVecPoint(0.0f, 0.02f, 0.02f) },
        { 0, 3, 3, 1.0f, 0.055f, 0, cVecPoint(0.0f, 0.01f, 0.0f),
          cVecPoint(0.0f, 0.01f, 0.0f) },
        { 0, 2, 2, 1.0f, 0.09f, 0, cVecPoint(0.0f, 0.195f, -0.03f),
          cVecPoint(0.0f, 0.195f, -0.03f) },
        { 0, 5, 5, 1.0f, 0.09f, 0, cVecPoint(-0.03f, -0.015f, 0.0f),
          cVecPoint(-0.03f, -0.015f, 0.0f) },
        { 0, 11, 11, 1.0f, 0.09f, 0, cVecPoint(0.03f, -0.015f, 0.0f),
          cVecPoint(0.03f, -0.015f, 0.0f) },
    };
    D_0061B030 = (ClothSphereInit[6]){
        { 0, 4, 4, 1.0f, 0.075f, 0, cVecPoint(0.0f, 0.06f, 0.02f),
          cVecPoint(0.0f, 0.06f, 0.02f) },
        { 0, 4, 4, 1.0f, 0.075f, 0, cVecPoint(0.0f, 0.02f, 0.02f),
          cVecPoint(0.0f, 0.02f, 0.02f) },
        { 0, 3, 3, 1.0f, 0.055f, 0, cVecPoint(0.0f, 0.01f, 0.0f),
          cVecPoint(0.0f, 0.01f, 0.0f) },
        { 0, 2, 2, 1.0f, 0.09f, 0, cVecPoint(0.0f, 0.195f, -0.03f),
          cVecPoint(0.0f, 0.195f, -0.03f) },
        { 0, 5, 5, 1.0f, 0.09f, 0, cVecPoint(-0.03f, -0.015f, 0.0f),
          cVecPoint(-0.03f, -0.015f, 0.0f) },
        { 0, 11, 11, 1.0f, 0.09f, 0, cVecPoint(0.03f, -0.015f, 0.0f),
          cVecPoint(0.03f, -0.015f, 0.0f) },
    };
    D_0061B150 = (ClothSphereInit[6]){
        { 0, 4, 4, 1.0f, 0.075f, 0, cVecPoint(0.0f, 0.06f, 0.02f),
          cVecPoint(0.0f, 0.06f, 0.02f) },
        { 0, 4, 4, 1.0f, 0.075f, 0, cVecPoint(0.0f, 0.02f, 0.02f),
          cVecPoint(0.0f, 0.02f, 0.02f) },
        { 0, 3, 3, 1.0f, 0.055f, 0, cVecPoint(0.0f, 0.01f, 0.0f),
          cVecPoint(0.0f, 0.01f, 0.0f) },
        { 0, 2, 2, 1.0f, 0.09f, 0, cVecPoint(0.0f, 0.195f, -0.03f),
          cVecPoint(0.0f, 0.195f, -0.03f) },
        { 0, 5, 5, 1.0f, 0.09f, 0, cVecPoint(-0.03f, -0.015f, 0.0f),
          cVecPoint(-0.03f, -0.015f, 0.0f) },
        { 0, 11, 11, 1.0f, 0.09f, 0, cVecPoint(0.03f, -0.015f, 0.0f),
          cVecPoint(0.03f, -0.015f, 0.0f) },
    };
}
