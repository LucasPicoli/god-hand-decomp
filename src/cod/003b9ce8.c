/* cygnus-2.96 matched TU. */
#include "godhand/CriServer.h"
#include "godhand/adxbObj.h"

/* Give the AC3 decoder its input joint and keep the second handle it already has. */
__attribute__((section(".text.AC3LINK_SetInSj")))
void AC3LINK_SetInSj(int ac3, int sj)
{
    CriServer *self = (CriServer *)ac3; /* ADX_BASIC keeps the decoder as an int */
    void *context;
    CriServer_getCallback(self, 0, &context);
    CriServer_setCallback(self, (void *)sj, context); /* a joint handle, kept as a pointer there */
}
