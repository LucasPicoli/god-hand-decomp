/* include/godhand/cEmSetPos.h - where a placed enemy stands. SN C++ only: it returns a cVecCtor. */
#ifndef GODHAND_CEMSETPOS_H
#define GODHAND_CEMSETPOS_H

#include "godhand/cVecCtor.h"

extern "C" {
#include "godhand/cEmSetParam.h"

/* The position of entry no in the room save, or D_00747B00 when there is no such entry
 * (00295510.cc). */
cVecCtor cEmSetParam_getSetDataPos(cEmSetParam *self, unsigned int no);
}

#endif
