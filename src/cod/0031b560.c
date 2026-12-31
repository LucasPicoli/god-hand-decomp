/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/capVu0.h"
#include "godhand/criStm.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/padWork.h"
#include "godhand/vu0.h"

/* Reads one controller into its pad state: buttons and their edges, the
 * stick axes and directions, the pressures, the stick angles and the
 * repeat bits. mode 0 reads a neutral pad, 2 port 1, any other port 0;
 * mode 1 first calls func_0031BDC8. */
__attribute__((section(".text.func_0031B560")))
void func_0031B560(PadWork *work, PadSample *st, int mode)
{
    unsigned char neutral[0x20];
    unsigned char *p;
    int n;
    int i;
    func_003A52F0(neutral, 0, 0x20);
    p = work->port[0].data;
    neutral[4] = 0x80;
    neutral[5] = 0x80;
    neutral[6] = 0x80;
    neutral[7] = 0x80;
    if (mode == 1) {
        func_0031BDC8((char *)work); /* (char *): it takes the work as bytes */
    }
    st->prev = st->held;
    if (mode == 2) {
        p = work->port[1].data;
    }
    if (mode == 0) {
        p = neutral;
    }
    st->held = p[2] << 8 | p[3];
    if (st->stickDpad) {
        if (!(st->held & 0xA000)) {
            if (st->stick[2] > 0xB0) {
                st->held |= 0x8000;
            }
            if (st->stick[2] < 0x50) {
                st->held |= 0x2000;
            }
        }
        if (!(st->held & 0x5000)) {
            if (st->stick[3] > 0xB0) {
                st->held |= 0x1000;
            }
            if (st->stick[3] < 0x50) {
                st->held |= 0x4000;
            }
        }
    }
    st->axis[2] = func_0031AF70(0xFF - p[4]);
    st->axis[3] = func_0031AF70(p[5]);
    if ((st->axis[2] > 0x40 || st->axis[2] < -0x40) && st->axis[3] == 0) {
        st->axis[3] = p[5] + 0x80;
    }
    if ((st->axis[3] > 0x40 || st->axis[3] < -0x30) && st->axis[2] == 0) {
        st->axis[2] = 0x7F - p[4];
    }
    st->axis[0] = func_0031AF70(0xFF - p[6]);
    st->axis[1] = func_0031AF70(p[7]);
    if ((st->axis[0] > 0x40 || st->axis[0] < -0x40) && st->axis[1] == 0) {
        st->axis[1] = p[7] + 0x80;
    }
    if ((st->axis[1] > 0x40 || st->axis[1] < -0x40) && st->axis[0] == 0) {
        st->axis[0] = 0x7F - p[6];
    }
    if (st->axis[0] > 0x50) {
        st->held |= 0x800000;
    }
    if (st->axis[0] < -0x50) {
        st->held |= 0x400000;
    }
    if (st->axis[1] > 0x50) {
        st->held |= 0x100000;
    }
    if (st->axis[1] < -0x50) {
        st->held |= 0x200000;
    }
    if (st->axis[2] > 0x50) {
        st->held |= 0x80000;
    }
    if (st->axis[2] < -0x50) {
        st->held |= 0x40000;
    }
    if (st->axis[3] > 0x50) {
        st->held |= 0x10000;
    }
    if (st->axis[3] < -0x50) {
        st->held |= 0x20000;
    }
    st->trg = (st->held ^ st->prev) & st->held;
    st->rel = (st->held ^ st->prev) & st->prev;
    st->stick[0] = p[4];
    st->stick[1] = p[5];
    st->stick[2] = p[6];
    st->stick[3] = p[7];
    st->press[3] = p[8];
    st->press[2] = p[9];
    st->press[0] = p[10];
    st->press[1] = p[11];
    st->press[4] = p[12];
    st->press[7] = p[13];
    st->press[5] = p[14];
    st->press[6] = p[15];
    st->press[8] = p[16];
    st->press[9] = p[17];
    st->press[10] = p[18];
    st->press[11] = p[19];
    st->ready = func_0031AF40(work, mode);
    st->angle = capVu0Atan2(-st->axis[0], st->axis[1]);
    {
        cVec from;
        cVec to;
        CVEC_TEMPS;
        struct cCamera *cam = D_005CAFF0[0];

        VU0_LQC2_SQC2_MEM(4, &from, &cam->target);
        VU0_LQC2_SQC2_MEM(4, &to, &cam->eye);
        CVEC_INIT_SUB(ret_, &from, &to);            /* target - eye, into ret_ */
        st->camAngle = Adjust_theta(st->angle + capVu0Atan2(ret_.x, ret_.z));
    }
    n = 1;
    if (D_007474A0.unk569 == 1) {
        n = 2;
    }
    for (i = 31; i >= 0; i--) {
        if (st->held & st->trg & 1 << i) {
            st->repWait[i] = n * 10;
            st->heldB |= 1 << i;
            st->repWaitFast[i] = n * 6;
            st->heldC |= 1 << i;
        } else if (st->held & 1 << i) {
            if (st->repWait[i] != 0) {
                st->repWait[i]--;
                st->heldB &= ~(1 << i);
            } else {
                st->repWait[i] = n * 2;
                st->heldB |= 1 << i;
            }
            if (st->repWaitFast[i] != 0) {
                st->repWaitFast[i]--;
                st->heldC &= ~(1 << i);
            } else {
                st->repWaitFast[i] = n * 2;
                st->heldC |= 1 << i;
            }
        } else {
            st->heldB &= ~(1 << i);
            st->repWait[i] = 0;
            st->heldC &= ~(1 << i);
            st->repWaitFast[i] = 0;
        }
    }
}
