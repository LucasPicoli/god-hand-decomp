/* include/godhand/cModelMesh.h - a value set on every mesh node of a model. */
#ifndef GODHAND_CMODELMESH_H
#define GODHAND_CMODELMESH_H

#include "godhand/cModel.h"

/* Store val in the node's slot idx (00155d60.c). */
void func_00155D60(cModelNode *node, long val, int idx);
/* Set value in slots 0 and 1 of every mesh node, through func_00155D60 (00149be8.c). */
void cObj_setMeshValue(cModel *self, long value);

#endif /* GODHAND_CMODELMESH_H */
