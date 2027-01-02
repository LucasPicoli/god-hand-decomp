/* include/godhand/cOl1c.h - cOl1c, a cOmBase with a spring mesh (method table D_00421BB8 names
 * the class 5cOl1c). */
#ifndef GODHAND_COL1C_H
#define GODHAND_COL1C_H

#include "godhand/cOmBase.h"
#include "godhand/springMesh.h"

typedef struct cOl1c {
    cOmBase base;
    char unk5E0[0xD80 - 0x5E0];
    SpringMesh mesh;                    /* 0xD80 (0x17C0C4) */
} cOl1c;

typedef char cOl1c_size_check[sizeof(cOl1c) == 0x1DB0 ? 1 : -1];

/* Move to pos and rot and rebuild the spring mesh on the object's parts (0017c028.cc). */
void func_0017C028(cOl1c *self, cVec *pos, cVec *rot);

#endif /* GODHAND_COL1C_H */
