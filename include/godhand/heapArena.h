/* include/godhand/heapArena.h - the memory arenas the allocators carve from (set up at 0x30ECF8).
 *
 * Retail's class is cHeap (_MemoryAlloc__FUiUiR5cHeap, free__5cHeapPv). Every block it hands
 * out has a 0x20-byte cHeapBlk header in front of it; the blocks form a list from head.
 */
#ifndef GODHAND_HEAPARENA_H
#define GODHAND_HEAPARENA_H

struct cHeap;

typedef struct cHeapBlk {
    struct cHeap *heap;         /* 0x00 the heap that owns the block */
    struct cHeapBlk *prev;      /* 0x04 */
    struct cHeapBlk *next;      /* 0x08 */
    unsigned int freeSize;      /* 0x0C free bytes after the used part */
    unsigned int usedSize;      /* 0x10 header plus user bytes */
    char unk14[0xC];
} cHeapBlk;                     /* 0x20 */
typedef char cHeapBlk_size_check[(sizeof(cHeapBlk) == 0x20) ? 1 : -1];

typedef struct cHeap {
    cHeapBlk *head;             /* 0x00 first block, at the arena's base; 0 when empty */
    unsigned int size;          /* 0x04 */
    int user;                   /* 0x08 */
    int unk0C;
} cHeap;                        /* 0x10 */
typedef char cHeap_size_check[(sizeof(cHeap) == 0x10) ? 1 : -1];

extern cHeap *D_003C3CF0;       /* the default arena */
extern cHeap D_00754200;
extern cHeap D_00754210;
extern cHeap D_00754220;
extern cHeap D_00754230;
extern cHeap D_00754240;
extern cHeap D_00754C10;
extern cHeap D_00754C20;

/* Place the arenas; with a0 1 all but the first. */
void func_0030ECF8(int a0);
void func_002A9528(cHeap *self);    /* constructor: clears the first two words */
void Arena_init(cHeap *self, void *base, unsigned int size, int user);
void func_002A94F0(cHeap *self);    /* one free block over the whole arena */
void func_002A9620(cHeap *self, cHeapBlk *blk, cHeapBlk *after);  /* link blk after `after` */
void *cHeap_allocFirstFit(cHeap *heap, unsigned int size, unsigned int align);
void cHeap_free(cHeap *self, void *p);
void *_MemoryAlloc(unsigned int size, unsigned int align, cHeap *heap);
/* operator new: size bytes, 16-aligned, from the default arena D_003C3CF0. */
void *func_0030F550(unsigned int size);
/* 16-byte aligned, from the default arena. */
void *func_0031C890(unsigned int size);

/* The heap a block came from, named in the header in front of it. */
static __inline__ cHeap *cHeap_ownerOf(void *p)
{
    return ((cHeapBlk *)p - 1)->heap;
}

/* Free p to the heap it came from, when it is set. */
#define FREE_BUF(p) if ((p) != 0) cHeap_free(cHeap_ownerOf(p), (p))

/* Build the object pools for the current room (001bfb80.c). Neither argument is read; retail
 * passes both (0x2A6220, 0x2A6228). */
void System_initPools(void *self, int room);

#endif /* GODHAND_HEAPARENA_H */
