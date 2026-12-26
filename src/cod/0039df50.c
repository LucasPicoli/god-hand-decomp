/* ee-2.9-991111 matched TU. */

extern void _motionVector(void *pic, int *mv, int p3, int p8,
                          int p9, int p10, int p11, int z);

__attribute__((section(".text._motionVectors")))
void _motionVectors(void *pic, char *mv, int p3, int *tbl, int idx,
                    int mtype, int p7, int p8,
                    int p9, int p10, int p11)
{
    int r;
    int *m;

    if (mtype == 1) {
        if (p7 == 0 && p10 == 0) {
            int *q;
            r = _sceMpegNextBit(pic, 1);
            q = (int *)(idx * 4 + (unsigned int)tbl);
            q[0] = r;
            q[2] = r;
        }
        m = (int *)(mv + idx * 8);
        _motionVector(pic, m, p3, p8, p9, p10, p11, 0);
        m[4] = m[0];
        m[5] = m[1];
    } else {
        int *w;
        int off;
        r = _sceMpegNextBit(pic, 1);
        w = (int *)(idx * 4 + (unsigned int)tbl);
        off = idx * 8;
        w[0] = r;
        _motionVector(pic, (int *)(mv + off), p3, p8, p9, p10, p11, 0);
        r = _sceMpegNextBit(pic, 1);
        off = off + 0x10;
        w[2] = r;
        _motionVector(pic, (int *)(mv + off), p3, p8, p9, p10, p11, 0);
    }
}
