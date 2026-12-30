/* cygnus-2.96 matched TU. */
#include "godhand/sfh.h"

extern int isEffectiveVer(SfhObj *o);
extern void *searchStmId(void *tbl, int id);

__attribute__((section(".text.getElemInfPtr")))
void *getElemInfPtr(SfhObj *o, int id)
{
    void *tbl;

    tbl = o->buf;
    if (isEffectiveVer(o) == 0) return 0;
    return searchStmId(tbl, id);
}
