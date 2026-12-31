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

/* Set, or clear when clear is 1, display flag 0x2000 on every mesh node of one layer. */
void SetField380Bit2000ForTag_1B7300(void *model, int layer, int clear);

#endif /* GODHAND_CMODELFN_H */
