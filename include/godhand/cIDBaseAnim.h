/* include/godhand/cIDBaseAnim.h - a flag helper for the cIDBase entry animation steps. */
#ifndef GODHAND_CIDBASEANIM_H
#define GODHAND_CIDBASEANIM_H

#include "godhand/cIDBase.h"

/* Set or clear an entry flag; on is tested as a byte. */
static inline void cIDBaseEnt_setFlag(cIDBaseEnt *ent, int bit, int on)
{
    if ((unsigned char)on)
        ent->flags |= bit;
    else
        ent->flags &= ~bit;
}

#endif
