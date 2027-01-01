/* include/godhand/drawQueue.h - the per-frame packet heap and the draw
 * queue that links packets into the DMA chain by kind and priority. */
#ifndef GODHAND_DRAWQUEUE_H
#define GODHAND_DRAWQUEUE_H

/* One list of the queue: a DMA tag per priority, the highest priority first (0x14FF28). */
typedef struct DrawList {
    unsigned long (*tag)[2];            /* 0x00 num tags of 16 bytes */
    char unk04[0x1C];
    unsigned int num;                   /* 0x20 */
} DrawList;

typedef struct DrawQueue {
    char unk000[0xB00];
    DrawList *list[10][2];              /* 0xB00 by kind, and by the frame's half (D_007476B0) */
    char unkB50[0xB58 - 0xB50];
    unsigned char depthShift;           /* 0xB58 func_0031A6B0 shifts its depth right by it */
} DrawQueue;

extern char D_00754C80[];               /* the draw queue, a DrawQueue */

/* Link the packets start..end in after list's tag for priority prio. */
void func_0014FF00(DrawList *list, unsigned int prio, void *start, void *end);

/* Take size bytes from this frame's packet heap; 0 when it is full. */
void *PostInc_D_00566E10_0015B0F0_15B0F0(int size);
/* The same, through a trampoline; Gp_draw_poly3 calls this one (0x15B518). */
void *Tramp_func_0015B0F0_0015B080_15B080(int size);
/* Pick this frame's packet-heap half (0015b0c0.c). */
void func_0015B0C0(void);

/* Link one packet into queue list kind at priority prio; kinds of 10 and up are dropped. */
void func_0031A600(void *queue, int kind, int prio, void *packet);
/* The same for the packets start..end; end 0 means start alone. */
void func_0031A650(void *queue, int kind, int prio, void *start, void *end);

extern int D_007476B0;                  /* bit 0 picks this frame's half of the double buffers */

#endif /* GODHAND_DRAWQUEUE_H */
