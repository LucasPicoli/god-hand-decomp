/* include/godhand/cNode.h - cNode, one node of the scene graph.
 *
 * A node keeps a name, links to its parent, first child and the two
 * neighbouring siblings, a local scale, a local translation and rotation,
 * and two 4x4 matrices: the local one at 0x50 and the world one at 0xB0.
 * The constructor gives both matrices the identity and attaches the node to
 * its parent. The method table sits at the end of the known part.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field nobody has named yet stays as unkNN padding. The object
 * size is not known, so there is no size check, only the offsets below.
 */
#ifndef GODHAND_CNODE_H
#define GODHAND_CNODE_H

#include "godhand/cOmBase.h"

typedef struct cNode {
    int name;                           /* 0x00 */
    struct cNode *parent;               /* 0x04 */
    struct cNode *child;                /* 0x08 first child */
    struct cNode *prev;                 /* 0x0C previous sibling */
    struct cNode *next;                 /* 0x10 next sibling */
    unsigned char flagA;                /* 0x14 */
    unsigned char flagB;                /* 0x15 */
    unsigned char flagC;                /* 0x16 */
    char unk17[9];
    cVec scale;                         /* 0x20 local scale, 1.0 at construction */
    cVec rot;                           /* 0x30 local rotation, cleared at construction */
    cVec trans;                         /* 0x40 local translation, cleared at construction */
    char matLocal[0x40];                /* 0x50 local matrix */
    int unk90;                          /* 0x90 cleared at construction */
    char unk94[0xC];
    char unkA0[0x10];                   /* 0xA0 cleared at construction */
    char matWorld[0x40];                /* 0xB0 world matrix */
    void *vt;                           /* 0xF0 method table */
} cNode;
typedef char cNode_scale_check[(int)&((cNode *)0)->scale == 0x20 ? 1 : -1];
typedef char cNode_rot_check[(int)&((cNode *)0)->rot == 0x30 ? 1 : -1];
typedef char cNode_trans_check[(int)&((cNode *)0)->trans == 0x40 ? 1 : -1];
typedef char cNode_vt_check[(int)&((cNode *)0)->vt == 0xF0 ? 1 : -1];

/* Set the node's local scale or translation to v's x, y and z; w is left alone. Nothing is copied
 * when v is the node's own field. Both first clear flagC and run cNode_clearActiveRecursive
 * (func_002B6400). Retail names them setLocalScale__5cNodeRC4cVec and
 * setLocalTranslation__5cNodeRC4cVec. */
void cNode_setLocalScale(cNode *self, const cVec *v);
void cNode_setLocalTranslation(cNode *self, const cVec *v);
/* Brings the node's world matrix up to date, its parents' first (001de7c8.c). */
void cNode_updateWorldMatrix(cNode *self);
/* The node's local translation, all four components (002e7750.cc). */
cVec func_002B6310(cNode *self);
/* *out = the node's local scale, all four components. Returns out. */
cVec *CopyVec16From20_B62E0(cVec *out, cNode *self);

/* *out = the node's local rotation, all four components (002b62f8.c). Returns out. */
cVec *func_002B62F8(cVec *out, cNode *self);
/* Set the node's local rotation to v's x, y and z, after func_002B6400 (001c8f30.c). */
void func_002B6230(cNode *self, const cVec *v);
/* Sets the node's local translation to pos minus its parent's world position. */
void cNode_setTranslationFromParent(void *self, cVec *pos);

/* Unlink the node from its parent's child list and clear its links. */
void func_002B5EC0(char *n);
/* Attach a node that has no parent as parent's last child. With parent 0,
 * detach the node and keep its world scale, rotation and translation as its
 * local ones. A node that already has a parent is left where it is. */
void func_002B5D58(void *arg, void *parent);
/* Child n, counted from the first. */
void *func_002B5E90(void *obj, int n);
/* The node's parent, or 0 (0x2B5E50). */
int func_002B5E50(void *a0);
/* How many children the node has (0x2B5E58). */
int func_002B5E58(cNode *self);
/* Detach every child onto a1, then unlink the node (0x2B5CF0). */
void func_002B5CF0(void *a0, void *a1);
/* Copy mtx into the node's world matrix (0x2B6350). */
void func_002B6350(cNode *self, const void *mtx);
/* Update the node's world matrix and return it (0x2B61B0, 00200cb0.c). */
float *CallThenReturnPlusB0_002B6420_2B61B0(void *node);
/* Update the node's local matrix and return it (0x2B6328, 00126770.c). */
float *func_002B6328(void *node);
/* *a0 = node a1's world scale (func_002B6080) or rotation (func_002B60D0),
 * read from its updated world matrix. Both return a0. */
void *func_002B6080(void *a0, void *a1);
void *func_002B60D0(void *a0, void *a1);
/* cNode's destructor: put back cNode's method table, then free the node
 * when bit 0 of a1 is set. Retail has two more copies of it, func_002FBDD8
 * and func_003028E8. */
void func_002B6568(void *a0, int a1);

/* Set the node's local translation so that it is at pos (x, y, z) in the world (00126918.c). */
void cNode_setTranslationFromWorld(void *self, float *pos);

#endif
