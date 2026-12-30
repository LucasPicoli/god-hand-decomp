/* include/godhand/arrayObj.h - a counted array with an allocator type record
 * (arrayAlloc 0x146F18, arrayFree 0x2A7280).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_ARRAYOBJ_H
#define GODHAND_ARRAYOBJ_H

typedef struct ArrayType {
    int unk00[4];
    short allocOfs;                         /* 0x10 this adjustment for the allocator */
    short pad12;
    void *(*alloc)(void *self, int size);   /* 0x14 */
    short offset;                           /* 0x18 this adjustment for free_fn */
    short pad1A;
    void (*free_fn)(void *self, void *items);  /* 0x1C */
    short initOfs;                          /* 0x20 this adjustment for the initialiser */
    short pad22;
    void (*init)(void *self, void *items, int size);  /* 0x24 */
} ArrayType;

typedef struct ArrayObj {
    void *items;        /* 0x00 */
    int count;          /* 0x04 */
    int elemSize;       /* 0x08 */
    int unk0C;
    int unk10;
    int unk14;
    ArrayType *type;    /* 0x18 */
} ArrayObj;

#endif
