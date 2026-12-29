/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

/* MPEG-2 sequence_display_extension(). */

__attribute__((section(".text._sequenceDisplayExtension")))
void _sequenceDisplayExtension(MpegDec *v)
{
	_sceMpegNextBit(v, 3);				/* video_format */
	if (_sceMpegNextBit(v, 1)) {			/* colour_description */
		_sceMpegNextBit(v, 8);			/* colour_primaries */
		_sceMpegNextBit(v, 8);			/* transfer_characteristics */
		v->matrix_coefficients = _sceMpegNextBit(v, 8);
	}
	v->display_horizontal_size = _sceMpegNextBit(v, 14);
	_sceMpegNextBit(v, 1);				/* marker_bit */
	v->display_vertical_size = _sceMpegNextBit(v, 14);
}
