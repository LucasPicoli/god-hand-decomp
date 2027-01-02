/* include/godhand/boxView.h - whether a model's box is in the camera's view. */
#ifndef GODHAND_BOXVIEW_H
#define GODHAND_BOXVIEW_H

#include "godhand/cModel.h"

/* 0 when the eight corners of box, placed by mtx, are all beyond one same side of the view, else 1
 * (001f8ad8.cc). */
int func_001F8AD8(cBox *box, float *mtx);
/* 0 when every corner of box, placed by mtx, is deeper in the view than limit, else 1
 * (001f8df8.cc). */
int func_001F8DF8(cBox *box, float *mtx, float limit);

#endif /* GODHAND_BOXVIEW_H */
