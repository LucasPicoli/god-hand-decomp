/* sn-2.95.3-136 */
#include "godhand/globals.h"
#include "godhand/eeRegs.h"

/* The sceGsStoreImage packet of 003958d8.c with BITBLTBUF and TRXREG held as whole register
 * words: this copy masks SPSM, RRW and RRH out of them itself. */
typedef struct GsStoreImageWords {
    u_int          vifcode[4];
    u_long         giftag[2];
    u_long         bitbltbuf;
    long           bitbltbufaddr;
    u_long         trxpos;
    long           trxposaddr;
    u_long         trxreg;
    long           trxregaddr;
    u_long         finish;
    long           finishaddr;
    u_long         trxdir;
    long           trxdiraddr;
} GsStoreImageWords;

extern void func_003B1F28(char *fmt, ...);
extern unsigned long Tramp_GsGetIMR_3964A0(void);
extern u_long func_00396008(u_long newMask);
extern u_long128 D_003C3CE0;

/* The game's copy of libgraph sceGsExecStoreImage: read a GS image back through the GIF/VIF1 path into dstaddr; -1 on a timeout. */
__attribute__((section(".text.func_0030E660")))
int func_0030E660(GsStoreImageWords *sp, u_long128 *dstaddr)
{
    u_char buf[16] __attribute__((aligned(16)));
    int w, h;
    int bytes;
    int n;
    int mod = 0;
    int qwc = 0;
    int rem = 0;
    int extra = 0;
    int hh;
    u_int cnt = 0;
    u_long imr;
    int j;

    hh = 0;
    w = sp->trxreg & 0xFFF;
    h = (sp->trxreg >> 32) & 0xFFF;
    switch ((sp->bitbltbuf >> 24) & 0x3F) {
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
            (sp->trxreg & 0xFFF) | ((u_long)hh << 32);
    }

    while (D1_CHCR & 0x100) {
        if (cnt++ > 0x1000000) {
            func_003B1F28(D_00450808);
            return -1;
        }
    }

    imr = func_00396008((Tramp_GsGetIMR_3964A0() | 0x200) & 0x7E00);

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
            func_003B1F28(D_00450808);
            return -1;
        }
    }

    while ((GS_CSR & 2) == 0) {
        if (cnt++ > 0x1000000) {
            func_003B1F28(D_00450840);
            VIF1_FIFO = D_003C3CE0;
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
                func_003B1F28(D_00450870);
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
                func_003B1F28(D_004508B0);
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
                func_003B1F28(D_004508B0);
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
                    func_003B1F28(D_004508B0);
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
    func_00396008(imr);
    GS_CSR = 2;
    VIF1_FIFO = D_003C3CE0;
    return 0;
}
