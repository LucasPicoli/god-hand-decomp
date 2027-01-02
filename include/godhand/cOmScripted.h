/* include/godhand/cOmScripted.h - a cOmBase object driven by a scripted sequence.
 *
 * The record is a cOmBase (0x5E0 bytes) plus a small tail: the sequence
 * state byte at 0x604, a "finished off" flag at 0x605, a "reward given" flag
 * at 0x606 and the damage record that cOmBase_checkDamage reads at 0x608.
 *
 * The class is retail's cOm51: its table D_00427400 starts with the function
 * that registers the type string at 0x4274B0 (0x1A6D3C). The cOmScripted name
 * is ours. The object is 0x690 bytes (0x315AE4).
 *
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_COMSCRIPTED_H
#define GODHAND_COMSCRIPTED_H

#include "godhand/cOmBase.h"
#include "godhand/objField.h"

/* seqState: the case func_001A6558 runs (0x1A6574). In 0 to 3 it waits for the hit that uses up the
 * hp, then for the broken part to land (0x1A698C). */
#define OMSCRIPTED_SEQ_READY  4     /* within 3 units of it, the player can start the sequence
                                     * (0x1A6A2C, 0x1A6A50) */
#define OMSCRIPTED_SEQ_RUN    5     /* the sequence runs: nothing to do (0x1A6A58) */

typedef struct cOmScripted {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x24];
    unsigned char seqState;             /* 0x604 */
    unsigned char dead;                 /* 0x605 set when a hit used up the hp */
    unsigned char rewarded;             /* 0x606 set once the sequence gave its reward (0x1A6BA0) */
    char unk607;
    int hitRecord;                      /* 0x608 damage record for cOmBase_checkDamage */
    char unk60C[0x630 - 0x60C];
    cOmBreakDebris debris;              /* 0x630 the part that breaks off (0x1A66B8, 0x1A674C) */
} cOmScripted;

#define COMSCRIPTED_OFFSET(f) ((int)&((cOmScripted *)0)->f)
typedef char cOmScripted_chk_seqState[COMSCRIPTED_OFFSET(seqState) == 0x604 ? 1 : -1];
typedef char cOmScripted_chk_rewarded[COMSCRIPTED_OFFSET(rewarded) == 0x606 ? 1 : -1];
typedef char cOmScripted_chk_hitRecord[COMSCRIPTED_OFFSET(hitRecord) == 0x608 ? 1 : -1];
typedef char cOmScripted_chk_debris[COMSCRIPTED_OFFSET(debris) == 0x630 ? 1 : -1];
typedef char cOmScripted_chk_size[sizeof(cOmScripted) == 0x690 ? 1 : -1];

/* "A00", the camera data the sequence plays (0x1A6B74). */
extern const char D_004273F8[];

/* The sequence's task, which cOmScripted_startSeq starts (0x1A6AB4). */
void func_001A6AF8(cOmScripted *self);
/* The object's step up to the sequence (001a6558.c). */
void func_001A6558(cOmScripted *self);
/* The action button's handler: start the sequence (001a6a78.c). */
void cOmScripted_startSeq(cOmScripted *self);

#endif
