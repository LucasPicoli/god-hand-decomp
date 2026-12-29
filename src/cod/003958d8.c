/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeRegs.h"

/* sceGsExecStoreImage - libgraph graphdev.c */

typedef struct {
    u_long SBP:14;
    u_long pad14:2;
    u_long SBW:6;
    u_long pad22:2;
    u_long SPSM:6;
    u_long pad30:2;
    u_long DBP:14;
    u_long pad46:2;
    u_long DBW:6;
    u_long pad54:2;
    u_long DPSM:6;
    u_long pad62:2;
} sceGsBitbltbuf;

typedef struct {
    u_long RRW:12;
    u_long pad12:20;
    u_long RRH:12;
    u_long pad44:20;
} sceGsTrxreg;

typedef struct {
    u_int          vifcode[4];
    u_long         giftag[2];
    sceGsBitbltbuf bitbltbuf;
    long           bitbltbufaddr;
    u_long         trxpos;
    long           trxposaddr;
    sceGsTrxreg    trxreg;
    long           trxregaddr;
    u_long         finish;
    long           finishaddr;
    u_long         trxdir;
    long           trxdiraddr;
} sceGsStoreImage;

extern void  func_003B1F28(char *fmt);
extern u_int GsGetIMR(void);           /* u_int here: the syscall's 64-bit return adds an instruction to this body */
extern u_int GsPutIMR(u_int imr);
extern u_long128 D_003F8570;


__attribute__((section(".text.sceGsExecStoreImage")))
int sceGsExecStoreImage(sceGsStoreImage *sp, u_long128 *dstaddr)
{
    u_char buf[16] __attribute__((aligned(16)));
    int w, h, psm;
    int bytes;
    int n;
    u_long128 iv;
    int mod = 0;
    int qwc = 0;
    int rem = 0;
    int extra = 0;
    int hh;
    u_int cnt = 0;
    u_int imr;
    int j;

    hh = 0;
    w = sp->trxreg.RRW;
    h = sp->trxreg.RRH;
    psm = sp->bitbltbuf.SPSM;
    switch (psm) {
    case 0:
    case 48:
        bytes = w * h * 4;
        mod = bytes & 15;
        rem = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xfffffff8;
        if (mod == 0) {
            hh = h;
            extra = 0;
        } else {
            hh = (h + 3) & 0x1FFC;
            n = (w * hh) >> 2;
            extra = n - qwc - rem - 1;
        }
        break;
    case 1:
    case 49:
        bytes = w * h * 3;
        mod = bytes & 15;
        rem = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xfffffff8;
        if (mod == 0) {
            hh = h;
            extra = 0;
        } else {
            hh = (h + 15) & 0x1FF0;
            n = (w * hh * 3) >> 4;
            extra = n - qwc - rem - 1;
        }
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        bytes = w * h * 2;
        mod = bytes & 15;
        rem = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xfffffff8;
        if (mod == 0) {
            hh = h;
            extra = 0;
        } else {
            hh = (h + 7) & 0xfffffff8;
            n = (w * hh) >> 3;
            extra = n - qwc - rem - 1;
        }
        break;
    case 19:
    case 27:
        bytes = w * h;
        mod = bytes & 15;
        rem = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xfffffff8;
        if (mod == 0) {
            hh = h;
            extra = 0;
        } else {
            hh = (h + 7) & 0xfffffff8;
            n = (w * hh) >> 4;
            extra = n - qwc - rem - 1;
        }
        break;
    case 20:
    case 36:
    case 44:
        bytes = (w * h) >> 1;
        mod = bytes & 15;
        rem = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xfffffff8;
        if (mod == 0) {
            hh = h;
            extra = 0;
        } else {
            hh = (h + 7) & 0xfffffff8;
            n = (w * hh) >> 5;
            extra = n - qwc - rem - 1;
        }
        break;
    }

    if (mod != 0) {
        *(u_long *)((u_int)&sp->trxreg | 0x20000000) =
            (u_long)(int)sp->trxreg.RRW | ((u_long)hh << 32);
    }

    while (D1_CHCR & 0x100) {
        if (cnt++ > 0x1000000) {
            func_003B1F28(D_0045DD80);
            return -1;
        }
    }

    imr = GsPutIMR(GsGetIMR() | 0x200);

    GS_CSR = 2;
    D1_QWC = 7;
    if (((u_int)sp & 0x70000000) == 0x70000000) {
        D1_MADR = ((u_int)sp & 0xFFFFFFF) | 0x80000000;
    } else {
        D1_MADR = (u_int)sp & 0xFFFFFFF;
    }
    D1_CHCR = 0x101;
    while (D1_CHCR & 0x100) {
        if (cnt++ > 0x1000000) {
            func_003B1F28(D_0045DD80);
            return -1;
        }
    }

    while ((GS_CSR & 2) == 0) {
        if (cnt++ > 0x1000000) {
            func_003B1F28(D_0045DDB8);
            VIF1_FIFO = D_003F8570;
            return -1;
        }
    }

    VIF1_STAT = 0x800000;
    GS_BUSDIR = 1;

    if (qwc != 0) {
        D1_QWC = qwc;
        if (((u_int)dstaddr & 0x70000000) == 0x70000000) {
            D1_MADR = ((u_int)dstaddr & 0xFFFFFFF) | 0x80000000;
        } else {
            D1_MADR = (u_int)dstaddr & 0xFFFFFFF;
        }
        D1_CHCR = 0x100;
        while (D1_CHCR & 0x100) {
            if (cnt++ > 0x1000000) {
                func_003B1F28(D_0045DDE8);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
    }

    for (j = 0; j < rem; j++) {
        while ((VIF1_STAT & 0x1F000000) == 0) {
            if (cnt++ > 0x1000000) {
                func_003B1F28(D_0045DE28);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
        dstaddr[qwc + j] = VIF1_FIFO;
    }

    if (mod != 0) {
        while ((VIF1_STAT & 0x1F000000) == 0) {
            if (cnt++ > 0x1000000) {
                func_003B1F28(D_0045DE28);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
        *(u_long128 *)buf = VIF1_FIFO;
        for (j = 0; j < mod; j++) {
            *((u_char *)dstaddr + (qwc + rem) * 16 + j) = buf[j];
        }
        for (j = 0; j < extra; j++) {
            while ((VIF1_STAT & 0x1F000000) == 0) {
                if (cnt++ > 0x1000000) {
                    func_003B1F28(D_0045DE28);
                    GS_CSR = 0x100;
                    GS_BUSDIR = 0;
                    GIF_CTRL = 1;
                    VIF1_FBRST = 1;
                    return -1;
                }
            }
            *(u_long128 *)buf = VIF1_FIFO;
        }
    }

    VIF1_STAT = 0;
    GS_BUSDIR = 0;
    GsPutIMR(imr);
    iv = D_003F8570;
    GS_CSR = 2;
    VIF1_FIFO = iv;
    return 0;
}
