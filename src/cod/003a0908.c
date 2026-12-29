/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

/* MPEG-2 quant_matrix_extension() -- Sony libmpeg ext.c::_quantMatrixExtension */

#define IPU_CMD (*(volatile unsigned int *)0x10002000)

__attribute__((section(".text._quantMatrixExtension")))
void _quantMatrixExtension(MpegDec *v)
{
	v->load_intra_quantiser_matrix = _sceMpegNextBit(v, 1);
	if (v->load_intra_quantiser_matrix) {
		func_003A0DE8(v);
		IPU_CMD = 0x50000000;
		v->cmd = 0x50000000;
		v->cmdIdle = 1;
		func_003A0DE8(v);
	}
	v->load_non_intra_quantiser_matrix = _sceMpegNextBit(v, 1);
	if (v->load_non_intra_quantiser_matrix) {
		func_003A0DE8(v);
		IPU_CMD = 0x58000000;
		v->cmd = 0x50000000;
		v->cmdIdle = 1;
		func_003A0DE8(v);
	}
	if (_sceMpegNextBit(v, 1))
		_sceMpegError(v, D_0045E858);
	if (_sceMpegNextBit(v, 1))
		_sceMpegError(v, D_0045E880);
}
