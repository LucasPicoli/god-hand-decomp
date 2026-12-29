/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

/* MPEG-2 sequence_header() -- Sony libmpeg ext.c::_sequenceHeader */

#define IPU_CMD  (*(volatile unsigned int *)0x10002000)
#define D4_CHCR  (*(volatile unsigned int *)0x1000B400)
#define D4_MADR  (*(volatile unsigned int *)0x1000B410)
#define D4_QWC   (*(volatile unsigned int *)0x1000B420)

__attribute__((section(".text._sequenceHeader")))
void _sequenceHeader(MpegDec *v)
{
	MpegCbData req;
	unsigned int n;
	int vsize;
	int r;

	v->first_picture_structure = 0;
	n = _sceMpegNextBit(v, 32);
	vsize = (n >> 8) & 0xFFF;
	v->horizontal_size = n >> 20;
	v->vertical_size = vsize;
	if (vsize > 2800)
		_sceMpegError(v, D_0045E7F8);

	n = _sceMpegNextBit(v, 30);
	v->bit_rate = n >> 12;
	v->vbv_buffer_size = (n >> 1) & 0x3FF;

	v->load_intra_quantiser_matrix = _sceMpegNextBit(v, 1);
	if (v->load_intra_quantiser_matrix) {
		func_003A0DE8(v);
		IPU_CMD = 0x50000000;
		v->cmd = 0x50000000;
		v->cmdIdle = 1;
		func_003A0DE8(v);
	} else {
		unsigned int p = (unsigned int)D_003FA280;
		unsigned int cmd = 0x50000000;
		req.type = 2;
		_sceMpegDispatchMpegCallback(v->mp, &req.type);
		func_003A0DE8(v);
		IPU_CMD = 0;
		func_003A0DE8(v);
		r = DIntr();
		D4_MADR = p & 0x0FFFFFFF;
		D4_QWC = 4;
		D4_CHCR = 0x101;
		if (r != 0)
			EIntr();
		IPU_CMD = cmd;
		v->cmd = 0x50000000;
		v->cmdIdle = 1;
		func_003A0DE8(v);
		req.type = 3;
		_sceMpegDispatchMpegCallback(v->mp, &req.type);
	}

	v->load_non_intra_quantiser_matrix = _sceMpegNextBit(v, 1);
	if (v->load_non_intra_quantiser_matrix) {
		func_003A0DE8(v);
		IPU_CMD = 0x58000000;
		v->cmd = 0x50000000;
		v->cmdIdle = 1;
		func_003A0DE8(v);
	} else {
		unsigned int p = (unsigned int)D_003FA2C0;
		unsigned int cmd = 0x58000000;
		req.type = 2;
		_sceMpegDispatchMpegCallback(v->mp, &req.type);
		func_003A0DE8(v);
		IPU_CMD = 0;
		func_003A0DE8(v);
		r = DIntr();
		D4_MADR = p & 0x0FFFFFFF;
		D4_QWC = 4;
		D4_CHCR = 0x101;
		if (r != 0)
			EIntr();
		IPU_CMD = cmd;
		v->cmd = 0x50000000;
		v->cmdIdle = 1;
		func_003A0DE8(v);
		req.type = 3;
		_sceMpegDispatchMpegCallback(v->mp, &req.type);
	}

	_extensionAndUserData(v);
	_initSeq(v->mp);
}
