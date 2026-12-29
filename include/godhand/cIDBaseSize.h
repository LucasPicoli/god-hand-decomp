/* include/godhand/cIDBaseSize.h - the size of an id entry as a vector. SN C++ only. */
#ifndef GODHAND_CIDBASESIZE_H
#define GODHAND_CIDBASESIZE_H

#include "godhand/cIDBase.h"
#include "godhand/cVecCtor.h"

/* The entry's size times its draw scale. */
static inline cVecCtor cIDBaseEnt_size(cIDBaseEnt *ent)
{
    return cVecCtor(ent->f68 * ent->drawSclX, ent->f6C * ent->drawSclY);
}

#endif
