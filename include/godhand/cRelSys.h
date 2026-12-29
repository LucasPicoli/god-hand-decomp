/* include/godhand/cRelSys.h - the relocatable-module slots.
 *
 * A slot holds a module file read into the heap (cRelSys_loadSlot, 001b9030.c). D_005E8640 is the
 * game's slot array. */
#ifndef GODHAND_CRELSYS_H
#define GODHAND_CRELSYS_H

typedef struct cRelSlot {
    void *data;                         /* 0x00 file contents, 0 when none */
    unsigned char ok;                   /* 0x04 link result */
    char pad05[3];
} cRelSlot;                             /* 0x08 */

typedef char cRelSlot_size_check[(sizeof(cRelSlot) == 8) ? 1 : -1];

extern cRelSlot D_005E8640[];

/* Release slots[0] if it is linked (001b5160.c). */
void func_002BE818(cRelSlot *slots);

#endif /* GODHAND_CRELSYS_H */
