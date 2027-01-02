/* include/godhand/cOm57.h - cOm57, a cOmBase with a spring mesh (method table D_00427A58 names
 * the class 5cOm57). */
#ifndef GODHAND_COM57_H
#define GODHAND_COM57_H

#include "godhand/cOmBase.h"
#include "godhand/springMesh.h"

typedef struct cOm57 {
    cOmBase base;
    char unk5E0[0xE40 - 0x5E0];
    SpringMesh mesh;                    /* 0xE40 (0x1A92AC) */
} cOm57;

typedef char cOm57_size_check[sizeof(cOm57) == 0x1E70 ? 1 : -1];

/* Move to pos and rot and rebuild the spring mesh on the object's parts (001a9210.cc). */
void func_001A9210(cOm57 *self, cVec *pos, cVec *rot);

#endif /* GODHAND_COM57_H */
