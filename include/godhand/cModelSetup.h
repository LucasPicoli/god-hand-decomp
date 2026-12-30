/* include/godhand/cModelSetup.h - cModel functions used when a model is set up and each frame.
 * The func_ names are ours until a name is known. */
#ifndef GODHAND_CMODELSETUP_H
#define GODHAND_CMODELSETUP_H

#include "godhand/cModel.h"

struct cWorldLight;

/* The head of a model's texture file as cModel_setupModel reads it: bytes 0 and 2 and the word at
 * 0xC (0x1497DC, 0x1497EC, 0x1497FC). Name and layout ours. */
typedef struct cModelTexHead {
    char magic[4];                      /* 0x0 "T??3" is tested */
    char unk04[8];
    int unk0C;                          /* 0xC */
} cModelTexHead;

/* Build self's mesh nodes from a model script and its texture file (00149738.cc). */
int cModel_setupModel(cModel *self, cModelScript *script, char *tex, int arg, int kind);
/* Put every part back in the script's base pose (00158198.cc). */
#ifdef __cplusplus
extern "C"
#endif
void func_00158198(cModel *self);
/* Drop the model's meshes (00149be8.c) and parts (00149e60.c). */
void cModel_removeMesh(cModel *self);
void func_00149E60(cModel *self);
/* 0 on failure. Assembly. */
int func_00149C20(cModel *self, cScrHeader *data);
/* Set up one mesh node from its mesh data; 0 on failure (00148420.c). */
int cModelNode_setupAlloc(cModelNode *node, cScrHeader *data, int b, int flags, int n, void *box,
                          void *arena);
/* The same with the node's packet data at buf; returns the end of it (001485a0.c). */
int func_001485A0(cModelNode *node, cScrHeader *data, int b, int flags, int n, void *box, int buf);
/* What cModel_setupModel ends with, by the first mesh's cScrHeader.partNum (below 2, or 2 and up);
 * 0 on failure. Assembly. */
int func_0014C328(cModel *self);
int func_0014BFE0(cModel *self);
/* Show or hide the mesh of that name (0014a338.c). */
int cModel_setMeshDisplay(cModel *self, char *name, int show);
/* Build part's local matrix (00150138.c). */
void cParts_calcLocal(cParts *part);
/* Assembly; takes the part and its model's objFlags. */
void func_001501D0(cParts *part, int objFlags);
/* The id cModel_Trans gives a per-node model, from its position. Assembly. */
int func_0031A6B0(void *queue, cVec *pos);
/* Assembly; cModel_Trans calls it for a model with texFlags bit 0x08000000. */
void func_0014D828(cModel *self, struct cWorldLight *light);

/* The number of mesh nodes the model has (000000.c). */
unsigned char cModel_getMeshNum(cModel *self);

#ifdef __cplusplus
/* Whether the script header's partNum is 2 or more (our name). Retail stores the
 * pointer and never reads it back (0x1499B0, 0x14A7B4), as binding a cScrHeader * to this
 * reference does; the count is read through a
 * reference so that the store stays ahead of the read (0x1499B4, 0x14A7B8). */
static __inline__ int cMeshData_isMulti(const cScrHeader *const &d)
{
    const unsigned short &num = d->partNum;

    return num >= 2;
}
#endif

#endif /* GODHAND_CMODELSETUP_H */
