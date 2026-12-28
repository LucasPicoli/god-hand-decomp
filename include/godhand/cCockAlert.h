/* include/godhand/cCockAlert.h - cCockAlert, a cockpit cIDBase display with
 * four entries.
 *
 * The class name is retail's: the vtable D_0041DC80 holds func_0013C220,
 * which builds it, cCockAlert_refillEntries, which restarts it, and
 * func_0013C318, which shows or hides its entries and advances it; its
 * type-info function (func_0013C558) registers "10cCockAlert" with base
 * "9cCockBase". The constructor stores the vtable pointer at 0x80
 * (0x1418EC). The method and field names are ours. The record is known up
 * to the end of `ent` (0xA8); its total size is not known.
 */
#ifndef GODHAND_CCOCKALERT_H
#define GODHAND_CCOCKALERT_H

#include "godhand/cIDBase.h"

#define COCKALERT_ENT_NUM 4

/* cCockAlert.showBits: the bit that asks for ent[i] to be shown (bits 31 down to 28). */
#define COCKALERT_SHOW(i) (0x80000000 >> (i))

typedef struct cCockAlert {
    cIDBaseObj base;                    /* 0x00 */
    char unk48[0x80 - sizeof(cIDBaseObj)];
    void *vtable;                       /* 0x80 */
    char unk84[0x90 - 0x84];
    int unk90;                          /* 0x90 */
    int showBits;                       /* 0x94 COCKALERT_SHOW, read at 0x13C33C */
    cIDBaseEnt *ent[COCKALERT_ENT_NUM]; /* 0x98 */
} cCockAlert;

typedef char cCockAlert_vtable_check[((int)&((cCockAlert *)0)->vtable == 0x80) ? 1 : -1];
typedef char cCockAlert_ent_check[((int)&((cCockAlert *)0)->ent == 0x98) ? 1 : -1];

/* Show each entry whose COCKALERT_SHOW bit is set and hide each whose bit is
 * clear (IDENT_FLAG_NO_DRAW), clear the four bits, then advance the display. */
void func_0013C318(cCockAlert *self);

#endif /* GODHAND_CCOCKALERT_H */
