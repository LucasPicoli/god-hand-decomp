/* ee-2.9-991111 matched TU. */

/* MPEG-2 copyright_extension() -- bit-field skip. */

extern int _sceMpegNextBit(void *v, int n);	/* getBits */

__attribute__((section(".text._copyrightExtension")))
int _copyrightExtension(void *v)
{
	_sceMpegNextBit(v, 1);	/* copyright_flag       */
	_sceMpegNextBit(v, 8);	/* copyright_identifier */
	_sceMpegNextBit(v, 1);	/* original_or_copy     */
	_sceMpegNextBit(v, 7);	/* reserved             */
	_sceMpegNextBit(v, 1);	/* marker_bit           */
	_sceMpegNextBit(v, 20);	/* copyright_number_1   */
	_sceMpegNextBit(v, 1);	/* marker_bit           */
	_sceMpegNextBit(v, 22);	/* copyright_number_2   */
	_sceMpegNextBit(v, 1);	/* marker_bit           */
	return _sceMpegNextBit(v, 22);	/* copyright_number_3   */
}
