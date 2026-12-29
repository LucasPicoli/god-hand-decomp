/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

/* MPEG-2 picture_coding_extension() -- Sony libmpeg ext.c::_pictureCodingExtension */

#define IPU_CTRL (*(volatile unsigned int *)0x10002010)

__attribute__((section(".text._pictureCodingExtension")))
int _pictureCodingExtension(MpegDec *v)
{
	int t;

	v->f_code[0][0] = _sceMpegNextBit(v, 4);
	v->f_code[0][1] = _sceMpegNextBit(v, 4);
	v->f_code[1][0] = _sceMpegNextBit(v, 4);
	v->f_code[1][1] = _sceMpegNextBit(v, 4);
	t = _sceMpegNextBit(v, 2);			/* intra_dc_precision */
	IPU_CTRL = (IPU_CTRL & 0xFFFCFFFF) | (t << 16);
	t = _sceMpegNextBit(v, 2);			/* picture_structure */
	v->picture_structure = t;
	if (v->first_picture_structure == 0)
		v->first_picture_structure = t;
	v->top_field_first = _sceMpegNextBit(v, 1);
	v->frame_pred_frame_dct = _sceMpegNextBit(v, 1);
	v->concealment_motion_vectors = _sceMpegNextBit(v, 1);
	t = _sceMpegNextBit(v, 1);			/* q_scale_type */
	IPU_CTRL = (IPU_CTRL & 0xFFBFFFFF) | (t << 22);
	t = _sceMpegNextBit(v, 1);			/* intra_vlc_format */
	IPU_CTRL = (IPU_CTRL & 0xFFDFFFFF) | (t << 21);
	t = _sceMpegNextBit(v, 1);			/* alternate_scan */
	IPU_CTRL = (IPU_CTRL & 0xFFEFFFFF) | (t << 20);
	v->repeat_first_field = _sceMpegNextBit(v, 1);
	_sceMpegNextBit(v, 1);				/* chroma_420_type */
	v->progressive_frame = _sceMpegNextBit(v, 1);
	if (_sceMpegNextBit(v, 1)) {			/* composite_display_flag */
		_sceMpegNextBit(v, 1);			/* v_axis */
		_sceMpegNextBit(v, 3);			/* field_sequence */
		_sceMpegNextBit(v, 1);			/* sub_carrier */
		_sceMpegNextBit(v, 7);			/* burst_amplitude */
		return _sceMpegNextBit(v, 8);		/* sub_carrier_phase */
	}
}
