#include "godhand/adxbObj.h"

extern int Forward33B658_3403C8(void);
extern void pl2enc_Encode(void *, short, short *, short *);
extern int Forward33B670_3403E0(void);

__attribute__((section(".text.PL2ENC_Encode")))
void PL2ENC_Encode(void *enc, short smpl, short *l, short *r)
{
    Forward33B658_3403C8();
    pl2enc_Encode(enc, smpl, l, r);
    Forward33B670_3403E0();
}
