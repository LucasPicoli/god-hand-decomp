/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

/* Sony libmpeg ext.c::_sceMpegNextHeader -- scan for the next MPEG-2 start code. */

__attribute__((section(".text._sceMpegNextHeader")))
int _sceMpegNextHeader(MpegDec *v)
{
	MpegCbData req;
	unsigned int code;

	for (;;) {
		if (v->abort != 0)
			return -1;
		flushByteBoundary(v);
		while (_sceMpegPeepBit(v, 24) != 1 && v->abort == 0)
			func_003A0E20(v, 8);
		code = _sceMpegNextBit(v, 32);
		switch (code) {
		case 0x1B3:
			_sequenceHeader(v);
			break;
		case 0x1B8:
			_groupOfPicturesHeader(v);
			break;
		case 0x100:
			_pictureHeader(v);
			req.type = 5;
			req.pts = -1;
			req.dts = -1;
			_sceMpegDispatchMpegCallback(v->mp, &req.type);
			v->pts = req.pts;
			v->dts = req.dts;
			return v->picture_coding_type;
		case 0x1B7:
			return 0;
		}
	}
}
