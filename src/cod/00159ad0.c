/* sn-2.95.3-136 matched TU. */
#include "godhand/RecTrack.h"
#include "godhand/fpu.h"

/* The value of a keyframe track at time t: move the cursor to the keys around t, then blend them
 * with a cubic. */
__attribute__((section(".text.func_00159AD0")))
float func_00159AD0(RecTrack *self, char *blob, RecHdr *in, float t)
{
    unsigned int frame;
    int stepped;
    float s, s2, s3;
    float w;
    float f;

    if (self->kind == 0) {
        return self->v0;
    }
    stepped = 0;
    frame = 0;
    /* frame = t rounded up, 0 when t is negative. The last step is assembly, see fpu.h: written
     * as if (f != t) frame++ it is 177 for 179 instructions. */
    if (!(t < 0.0f)) {
        FPU_CVT_W_S(w, t);
        FPU_CVT_S_W(f, w);
        FPU_MFC1(frame, w);
        FPU_INC_IF_NE_S(frame, f, t);
    }
    if (t < self->t0) {
        RecDecode_readHeader(self, blob, in);
    }
    switch (self->kind) {
    case RECTRACK_KIND_BYTES:
        while (self->t1 < frame) {
            stepped = 1;
            self->t0 = self->t1;
            self->cur += 4;
            /* (unsigned char *): cur is a byte cursor; this kind's key starts with a byte */
            self->t1 += *(unsigned char *)self->cur;
        }
        break;
    case RECTRACK_KIND_SHORTS:
        while (self->t1 < frame) {
            stepped = 1;
            self->cur += 8;
            self->t0 = self->t1;
            /* (unsigned short *): this kind's key starts with a halfword */
            self->t1 = *(unsigned short *)self->cur;
        }
        break;
    case RECTRACK_KIND_SHORTS2:
        while (self->t1 < frame) {
            stepped = 1;
            self->cur += 0x10;
            self->t0 = self->t1;
            /* (unsigned short *): this kind's key starts with a halfword */
            self->t1 = *(unsigned short *)self->cur;
        }
        break;
    }
    if (stepped) {
        QuantBox_decodeBounds(self);
    }
    if (self->t0 == t) {
        return self->v0;
    }
    if (self->t1 == t) {
        return self->v1;
    }
    switch (self->kind) {
    case RECTRACK_KIND_BYTES:
    case RECTRACK_KIND_SHORTS:
    case RECTRACK_KIND_SHORTS2:
        s = (t - self->t0) / (self->t1 - self->t0);
        s2 = s * s;
        s3 = s2 * s;
        return self->v0 * (2.0f * s3 - 3.0f * s2 + 1.0f)
             + self->v1 * (-(2.0f * s3) + 3.0f * s2)
             + self->tanIn * (s3 - s2 - s2 + s)
             + self->tanOut * (s3 - s2);
    }
    return self->v0;
}
