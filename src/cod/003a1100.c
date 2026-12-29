/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

/* MPEG-2 picture_display_extension() -- Sony libmpeg ext.c::_pictureDisplayExtension */

__attribute__((section(".text._pictureDisplayExtension")))
void _pictureDisplayExtension(MpegDec *v)
{
	int n;
	int i;

	if (v->progressive_sequence) {
		if (v->repeat_first_field)
			n = v->top_field_first ? 3 : 2;
		else
			n = 1;
	} else if (v->picture_structure != MPEG_FRAME_PICTURE) {
		n = 1;
	} else {
		n = v->repeat_first_field ? 3 : 2;
	}
	for (i = 0; i < n; i++) {
		v->frame_centre_horizontal_offset[i] = _sceMpegNextBit(v, 16);
		_sceMpegNextBit(v, 1);	/* marker_bit */
		v->frame_centre_vertical_offset[i] = _sceMpegNextBit(v, 16);
		_sceMpegNextBit(v, 1);	/* marker_bit */
	}
}
