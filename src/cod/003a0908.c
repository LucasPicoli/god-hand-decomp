/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

/* MPEG-2 quant_matrix_extension() -- Sony libmpeg ext.c::_quantMatrixExtension */

extern int _sceMpegNextBit(void *v, int n);		/* getBits */
extern void func_003A0DE8(void *v);			/* _waitIpuIdle */

#define IPU_CMD (*(volatile unsigned int *)0x10002000)

typedef struct {
	char _pad0[0x828];
	int ipu_busy;			/* 0x828 */
	unsigned int ipu_cmd;		/* 0x82C */
	char _pad1[0x20];
	int load_intra_quantiser_matrix;	/* 0x850 */
	int load_non_intra_quantiser_matrix;	/* 0x854 */
} Mpeg;

__attribute__((section(".text._quantMatrixExtension")))
void _quantMatrixExtension(Mpeg *v)
{
	v->load_intra_quantiser_matrix = _sceMpegNextBit(v, 1);
	if (v->load_intra_quantiser_matrix) {
		func_003A0DE8(v);
		IPU_CMD = 0x50000000;
		v->ipu_cmd = 0x50000000;
		v->ipu_busy = 1;
		func_003A0DE8(v);
	}
	v->load_non_intra_quantiser_matrix = _sceMpegNextBit(v, 1);
	if (v->load_non_intra_quantiser_matrix) {
		func_003A0DE8(v);
		IPU_CMD = 0x58000000;
		v->ipu_cmd = 0x50000000;
		v->ipu_busy = 1;
		func_003A0DE8(v);
	}
	if (_sceMpegNextBit(v, 1))
		_sceMpegError(v, D_0045E858);
	if (_sceMpegNextBit(v, 1))
		_sceMpegError(v, D_0045E880);
}
