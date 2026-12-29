/* include/godhand/clothInit.h - the cloth sphere tables as their static initializers write them
 * (C++ only). */
#ifndef GODHAND_CLOTHINIT_H
#define GODHAND_CLOTHINIT_H

#include "godhand/cloth.h"

/* cVec with its three-float constructor (w is 1.0). */
struct cVecPoint : cVec {
    cVecPoint(float fx, float fy, float fz)
    {
        x = fx;
        y = fy;
        z = fz;
        w = 1.0f;
    }
};

/* ClothSphere with constructed points, so that a whole table can be assigned as an array. */
struct ClothSphereInit {
    unsigned short type;
    unsigned char boneA;
    unsigned char boneB;
    float blend;
    float radius;
    int unk0C;
    cVecPoint ofsA;
    cVecPoint ofsB;
};

typedef char ClothSphereInit_chk_size[sizeof(ClothSphereInit) == sizeof(ClothSphere) ? 1 : -1];

extern "C" {
extern ClothSphereInit D_00585660[4];
extern ClothSphereInit D_0061A9A0[2];
extern ClothSphereInit D_0061AA00[4];
extern ClothSphereInit D_0061AAC0[5];
extern ClothSphereInit D_0061ABB0[2];
extern ClothSphereInit D_0061AC10[4];
extern ClothSphereInit D_0061ACD0[4];
extern ClothSphereInit D_0061AD90[8];
extern ClothSphereInit D_0061AF10[6];
extern ClothSphereInit D_0061B030[6];
extern ClothSphereInit D_0061B150[6];
}

#endif /* GODHAND_CLOTHINIT_H */
