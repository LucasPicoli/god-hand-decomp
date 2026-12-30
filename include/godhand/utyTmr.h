/* include/godhand/utyTmr.h - the CRI utility timer (UTY_GetTmr, UTY_InitTmr; src/cod/00360*.c).
 *
 * The type and field names are ours.
 */
#ifndef GODHAND_UTYTMR_H
#define GODHAND_UTYTMR_H

/* A 64-bit tick count kept from the 16-bit hardware timer. */
typedef struct Timer360 {
    unsigned long long count;
    unsigned short last;
    unsigned short pad[3];
} Timer360;

#endif /* GODHAND_UTYTMR_H */
