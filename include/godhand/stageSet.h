/* include/godhand/stageSet.h - stage set-data mesh placement (0x31D1B0..0x31D6E0).
 *
 * A set-data group has a model script's layout (cModelScript): the number of its mesh descriptors
 * and an offset to each. func_0031D3D0 builds one object per descriptor. One flagged 0x400000 also
 * queues a mesh pair (D_007558A8, count in GameWork.pairNum) that func_0031D2F8 later adds to a
 * model.
 */
#ifndef GODHAND_STAGESET_H
#define GODHAND_STAGESET_H

typedef struct MeshPair {
    int a;
    int b;
} MeshPair;

extern MeshPair D_007558A8[];   /* 32 entries */

extern void func_0031D2B8(int a, int b);
struct cModel;
struct cModelNode;
struct cModelScript;
struct cMeshInfo;
struct cScrHeader;
struct cBox;

/* Build the stage object of descriptor idx from its mesh data (0031d3d0.c). */
extern void func_0031D3D0(struct cMeshInfo *set, struct cScrHeader *mesh, int idx,
                          unsigned char hide);
/* Build every object of a set-data group; returns how many (0031d2b8.c). */
extern int func_0031D658(struct cModelScript *grp, unsigned char hide);

struct HeapList;

/* Take an entry from the pool, cleared; 0 when it is empty (00149488.c). */
extern void *EntPool_allocClear(struct HeapList *self);
/* A new mesh node, 0 when none is free (00147460.c). */
extern struct cModelNode *GetActiveState_149310(void);
extern struct cBox *cBoundingBox(struct cBox *box); /* C++ ctor, returns this (001ee768.c) */
extern void cBoundingBox__dtor(struct cBox *box, int mode);
extern void cModel_addMesh(struct cModel *self, struct cModelNode *node, struct cBox *box);

#endif
