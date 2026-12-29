/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"
#include "godhand/eeRegs.h"

/* IPU bitstream: skip to the next byte boundary. */




__attribute__((section(".text.flushByteBoundary")))
void flushByteBoundary(void *v)
{
	int n;

	func_003A0DE8(v);
	n = (-(int)(IPU_BP & 7)) & 7;
	if (n != 0)
		func_003A0E20(v, n);
}
