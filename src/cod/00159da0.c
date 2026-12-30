/* sn-2.95.3-136 matched TU. */

#include "godhand/RecTrack.h"

extern float func_00156508(unsigned int v);
extern void func_00156550(float *dst, void *src);

typedef struct { char b[16]; } T16;

/* Decode a quantised 2D box into floats. Kind 1 stores bytes scaled by a table pair, kind 3 shorts, kind 5 floats. */
__attribute__((section(".text.QuantBox_decodeBounds")))
void QuantBox_decodeBounds(RecTrack *self)
{
    switch (self->kind) {
    case 0:
        break;
    case 1: {
        unsigned short *r;
        /* (unsigned short *): src is a char pointer; this kind's header is halfwords */
        float sx = func_00156508(((unsigned short *)self->src)[0]);
        float sy;
        T16 cp;
        int in[4];
        unsigned char *q;
        unsigned char *q4;
        /* (unsigned short *): the same */
        sy = func_00156508(((unsigned short *)self->src)[1]);
        /* (unsigned short *): the same */
        r = (unsigned short *)self->src;
        in[0] = r[2];
        r++;    /* no-op pair: gives the range pointer two more references, */
        r--;    /* which is retail's v1/v0 pick for the four fill words */
        in[1] = r[3];
        in[2] = r[4];
        in[3] = r[5];
        cp = *(T16 *)in;
        func_00156550((float *)in, &cp);
        /* (unsigned char *): the key values are unsigned bytes, cur is a char pointer */
        q = (unsigned char *)self->cur;
        q4 = q - 4;
        self->v1 = (float)q[1] * sy + sx;
        self->tanOut = (float)q[2] * ((float *)in)[1] + ((float *)in)[0];
        self->v0 = (float)q4[1] * sy + sx;
        self->tanIn = (float)q4[3] * ((float *)in)[3] + ((float *)in)[2];
        break;
    }
    case 3: {
        unsigned short *d = (unsigned short *)self->cur;
        float *r = (float *)self->src;
        unsigned short *e = d - 4;
        self->v1 = (float)d[1] * r[1] + r[0];
        self->tanOut = (float)d[2] * r[3] + r[2];
        self->v0 = (float)e[1] * r[1] + r[0];
        self->tanIn = (float)e[3] * r[5] + r[4];
        break;
    }
    case 5: {
        float *d = (float *)self->cur;
        float *e = d - 4;
        self->v0 = e[1];
        self->v1 = d[1];
        self->tanIn = e[3];
        self->tanOut = d[2];
        break;
    }
    }
}
