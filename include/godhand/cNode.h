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
    char unk30[0x20];                   /* 0x30 local translation and rotation, cleared at construction */
    char matLocal[0x40];                /* 0x50 local matrix */
    int unk90;                          /* 0x90 cleared at construction */
    char unk94[0xC];
    char unkA0[0x10];                   /* 0xA0 cleared at construction */
    char matWorld[0x40];                /* 0xB0 world matrix */
    void *vt;                           /* 0xF0 method table */
} cNode;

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
/* *a0 = node a1's world scale (func_002B6080) or rotation (func_002B60D0),
 * read from its updated world matrix. Both return a0. */
void *func_002B6080(void *a0, void *a1);
void *func_002B60D0(void *a0, void *a1);
/* cNode's destructor: put back cNode's method table, then free the node
 * when bit 0 of a1 is set. Retail has two more copies of it, func_002FBDD8
 * and func_003028E8. */
void func_002B6568(void *a0, int a1);

#endif
