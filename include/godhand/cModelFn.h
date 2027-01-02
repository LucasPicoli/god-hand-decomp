/* include/godhand/cModelFn.h - cModel methods more than one unit calls.
 *
 * cModel.h holds the record. Many units still declare these themselves, with their own
 * parameter types. */
#ifndef GODHAND_CMODELFN_H
#define GODHAND_CMODELFN_H

#include "godhand/cModel.h"

void cModel_calcParts(cModel *self);
void cModel_calcWorldParts(cModel *self);
void cModel_calcNullPart(cModel *self);
/* Set the model's rotation order (cModel.rotOrder). */
void cParts_setRotationOrder(void *self, int order);
void IK_InverseKinematics(void *ik, void *self);
cModelNode *cModel_getMeshPtr_14B730(cModel *self, char *name);
/* Mesh node n of the model's list; the first node when the list is shorter. */
cModelNode *cModel_getMeshPtr(cModel *self, int n);

/* A texture exchange table: a list of texture keys, then groups of (slot, key index) pairs. Each
 * group is a count byte and its pairs. */
typedef struct cTexTable {
    int magic;                          /* 0x00 D_0041EA80 */
    unsigned short groupNum;            /* 0x04 */
    unsigned short keyNum;              /* 0x06 */
    long key[1];                        /* 0x08 keyNum keys, then the groups */
} cTexTable;

/* Fill the model's texture slots from group n of tbl, with the textures of tex. 1 when tbl is valid
 * and has that group, else 0 (00149ad8.c). */
int cModel_setTextureExchange(cModel *self, void *tex, cTexTable *tbl, int n);

/* Set, or clear when clear is 1, display flag 0x2000 on every mesh node of one layer. */
void SetField380Bit2000ForTag_1B7300(void *model, int layer, int clear);

#endif /* GODHAND_CMODELFN_H */
