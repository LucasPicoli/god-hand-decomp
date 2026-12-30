#include "godhand/cScenario.h"
#include "godhand/cMessDrawFontCode.h"
extern int cMessage_ckMessage(int, int);

__attribute__((section(".text.cScenario_isMessOn")))
int cScenario_isMessOn(cScenario *self)
{
    if (self->messNo == 0xFFFF)
        return 0;
    /* (int): cMessage_ckMessage takes it as an int */
    return cMessage_ckMessage((int)D_003C23A4, self->messNo);
}
