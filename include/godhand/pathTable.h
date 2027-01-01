/* include/godhand/pathTable.h - the disc's path table, D_00580D40 (GodHand.fst).
 *
 * func_001FF858 loads it and func_001FFA68 looks a path up in it.
 */
#ifndef GODHAND_PATHTABLE_H
#define GODHAND_PATHTABLE_H

#define PATHNODE_DIR    1       /* child is the directory's first node */

typedef struct PathNode {
    unsigned char type;                 /* 0x0 1 = directory, 2 = file, 3 = end of list, 0 = none */
    char unk1[3];
    char *name;                         /* 0x4 an offset in the file, until loaded */
    struct PathNode *child;             /* 0x8 */
} PathNode;                             /* 0xC */

typedef struct PathTable {
    PathNode *root;                     /* 0x00 */
    char unk04[8];
    int count;                          /* 0x0C nodes whose offsets are converted */
    char *names;                        /* 0x10 the file's buffer, then its name strings */
    char unk14[4];
    char busy;                          /* 0x18 set while LoadAndWaitReady_1FFBF0 waits */
    char alias[0x20];                   /* 0x19 "Release", lower-cased */
} PathTable;

/* The head of GodHand.fst. */
typedef struct PathHead {
    int unk0[2];
    int namesOfs;                       /* 0x8 */
    int nodesOfs;                       /* 0xC */
} PathHead;

extern PathTable D_00580D40;            /* the game's path table */

extern char D_0042C6B0[];               /* "Release" */
extern char D_0042C6B8[];               /* "_DATA.AFS" */
extern char D_0042C6C8[];               /* "GodHand.fst" */

/* Mount _DATA.AFS, load GodHand.fst and turn the nodes' offsets into pointers; returns 1.
 * root is not read. */
int func_001FF858(PathTable *self, char *root);
/* Mount the named archive; busy is set while it waits. */
void LoadAndWaitReady_1FFBF0(PathTable *self, char *name);
/* Read the named file into a new buffer and return it; self is not read. */
char *AllocSlotEntry_1FFC60(PathTable *self, char *name);

#endif
