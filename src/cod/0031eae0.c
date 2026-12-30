/* ee-2.9-991111 matched TU. */
#include "godhand/sceDma.h"
#include "godhand/fpBit.h"

extern void __unpack_d(void *a0, void *a1);
extern float __make_fp(int class, unsigned int sign, int exp, unsigned int frac);

__attribute__((section(".text.dptofp")))
float dptofp(double a0)
{
    fp_number_type buf;
    long long frac;
    unsigned int sffrac;
    __unpack_d(&a0, &buf);
    frac = buf.fraction.ll;
    sffrac = (unsigned int)(frac >> 30);
    if (frac & 0x3FFFFFFF)
        sffrac |= 1;
    return __make_fp(buf.class, buf.sign, buf.normal_exp, sffrac);
}

__attribute__((section(".text.sceDmaSendN")))
void sceDmaSendN(sceDmaChan *chan, void *addr, int qwc)
{
    unsigned int src = CheckAddress((unsigned int)addr);
    WaitDma(chan);
    if ((unsigned int)chan->madr != 0xFFFFFFFFU)
        chan->madr = (void *)src;
    chan->qwc = qwc;
    chan->chcr = (chan->chcr & ~0xC) | 0x101;
}
