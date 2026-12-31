/* include/godhand/vblank.h - state shared with the vblank handler (func_0030B148). */
#ifndef GODHAND_VBLANK_H
#define GODHAND_VBLANK_H

/* Vblanks counted by the handler; the wait loop at 0x30AD7C reloads it each pass and
 * compares it unsigned (sltu). */
extern volatile unsigned int D_00753D80;
/* Nonzero while the packet waits to go. The handler clears it, so it is volatile: the main loop
 * stores it before its branch (0x30AD6C) and reads it again after its wait (0x30ADF4, 0x30AE94). */
extern volatile int D_00753D84;
/* The packet the handler sends to GIF (0x1000 bytes). */
extern char D_00752D80[];

/* The end-of-frame display: builds that packet (0030b870.c); half != 0 draws one field. */
void func_0030B870(int half);

#endif /* GODHAND_VBLANK_H */
