#include "godhand/criDtr.h"

__attribute__((section(".text.DTR_Start")))
void DTR_Start(DtrObj *dtr)
{
    dtr->stat = 1;
    dtr->total = 0;
}
