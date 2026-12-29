/* include/godhand/drawQueue.h - the per-frame packet heap and the draw
 * queue that links packets into the DMA chain by kind and priority. */
#ifndef GODHAND_DRAWQUEUE_H
#define GODHAND_DRAWQUEUE_H

extern char D_00754C80[];               /* the draw queue */

/* Take size bytes from this frame's packet heap; 0 when it is full. */
void *PostInc_D_00566E10_0015B0F0_15B0F0(int size);

/* Link one packet into queue list kind at priority prio; kinds of 10 and up are dropped. */
void func_0031A600(void *queue, int kind, int prio, void *packet);
/* The same for the packets start..end; end 0 means start alone. */
void func_0031A650(void *queue, int kind, int prio, void *start, void *end);

extern int D_007476B0;                  /* bit 0 picks this frame's half of the double buffers */

#endif /* GODHAND_DRAWQUEUE_H */
