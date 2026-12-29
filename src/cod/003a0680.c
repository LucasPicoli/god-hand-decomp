/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

/* MPEG-2 picture_header() -- Sony libmpeg ext.c::_pictureHeader */

__attribute__((section(".text._pictureHeader")))
void _pictureHeader(MpegDec *v)
{
	int tr;
	int ok;
	int prev;
	int m;

	tr = _sceMpegNextBit(v, 10);		/* temporal_reference */
	v->picture_coding_type = _sceMpegNextBit(v, 3);
	_sceMpegNextBit(v, 16);			/* vbv_delay */
	if (v->picture_coding_type == MPEG_P_TYPE || v->picture_coding_type == MPEG_B_TYPE) {
		v->full_pel_forward_vector = _sceMpegNextBit(v, 1);
		v->forward_f_code = _sceMpegNextBit(v, 3);
	}
	if (v->picture_coding_type == MPEG_B_TYPE) {
		v->full_pel_backward_vector = _sceMpegNextBit(v, 1);
		v->backward_f_code = _sceMpegNextBit(v, 3);
	}
	while (_sceMpegNextBit(v, 1))		/* extra_bit_picture */
		func_003A0E20(v, 8);		/* extra_information_picture */
	_extensionAndUserData(v);

	ok = 0;
	prev = 0;
	if (v->picture_coding_type != MPEG_B_TYPE && tr != 0) {
		if (tr < 0)
			ok = (v->wrap_flag == 0);
		v->wrap_flag = 0;
		prev = tr;
	}
	v->display_index = v->base_index + tr;
	if (ok && prev >= tr)
		v->display_index = v->base_index + tr + 0x400;
	m = v->max_index;
	if (m < v->display_index)
		m = v->display_index;
	v->max_index = m;
}
