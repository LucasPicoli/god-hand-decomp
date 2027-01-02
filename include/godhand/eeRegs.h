/* include/godhand/eeRegs.h - the EE's hardware registers that the code uses, under the names of
 * Sony's eeregs.h, each as the register itself (an lvalue, not a pointer). sceDma.h has the view
 * of a whole DMA channel. The casts here make a register of a fixed address. volatile: the
 * hardware changes them, or acts on each access. IPU_BUSY and the bit names are ours. */
#ifndef GODHAND_EEREGS_H
#define GODHAND_EEREGS_H

#include "godhand/eetypes.h"

/* Timers */
#define T0_COUNT    (*(volatile u_int *)0x10000000)
#define T0_MODE     (*(volatile u_int *)0x10000010)
#define T0_COMP     (*(volatile u_int *)0x10000020)
#define T1_COUNT    (*(volatile u_int *)0x10000800)
/* cast: timer 1 mode at 0x10000810, written at 0x30ACCC */
#define T1_MODE     (*(volatile u_int *)0x10000810)
#define T2_COUNT    (*(volatile u_int *)0x10001000)
#define T2_MODE     (*(volatile u_int *)0x10001010)
#define T3_MODE     (*(volatile u_int *)0x10001810)
/* bits of every Tn_MODE */
#define T_MODE_EQUF     0x400   /* the compare value was reached; writing 1 clears it */
#define T_MODE_OVFF     0x800   /* the count overflowed; writing 1 clears it */

/* IPU */
#define IPU_CMD     (*(volatile u_int *)0x10002000)  /* as written; read it with IPU_CMD_RESULT */
#define IPU_CMD_RESULT (*(volatile long long *)0x10002000)  /* ld in retail; negative while busy.
                                                             * The name is ours. */
#define IPU_CTRL    (*(volatile u_int *)0x10002010)
#define IPU_BP      (*(volatile u_int *)0x10002020)
#define IPU_TOP     (*(volatile u_long *)0x10002030)
#define IPU_CTRL_ECD    0x4000      /* error code detected */
#define IPU_CTRL_RST    0x40000000  /* reset */
/* cast: retail tests BUSY, bit 31 of IPU_CTRL, as the sign (bltz) */
#define IPU_BUSY        ((int)IPU_CTRL < 0)

/* VIF0 */
#define VIF0_FBRST  (*(volatile u_int *)0x10003810)
#define VIF0_ERR    (*(volatile u_int *)0x10003820)
#define VIF0_MARK   (*(volatile u_int *)0x10003830)

/* GIF and VIF1 */
#define GIF_CTRL    (*(volatile u_int *)0x10003000)
#define GIF_STAT    (*(volatile u_int *)0x10003020)
#define VIF1_STAT   (*(volatile u_int *)0x10003C00)
#define VIF1_FBRST  (*(volatile u_int *)0x10003C10)

/* FIFOs */
#define VIF0_FIFO   (*(volatile u_long128 *)0x10004000)
#define VIF1_FIFO   (*(volatile u_long128 *)0x10005000)
#define IPU_in_FIFO (*(volatile u_long128 *)0x10007010)

/* DMA channel 1: VIF1 */
#define D1_CHCR     (*(volatile u_int *)0x10009000)
#define D1_MADR     (*(volatile u_int *)0x10009010)
#define D1_QWC      (*(volatile u_int *)0x10009020)
#define D1_TADR     (*(volatile u_int *)0x10009030)

/* DMA channel 2: GIF */
#define D2_CHCR     (*(volatile u_int *)0x1000A000)
#define D2_MADR     (*(volatile u_int *)0x1000A010)
#define D2_QWC      (*(volatile u_int *)0x1000A020)

/* DMA channel 3: from IPU */
#define D3_CHCR     (*(volatile u_int *)0x1000B000)
#define D3_MADR     (*(volatile u_int *)0x1000B010)
#define D3_QWC      (*(volatile u_int *)0x1000B020)

/* DMA channel 4: to IPU */
#define D4_CHCR     (*(volatile u_int *)0x1000B400)
#define D4_MADR     (*(volatile u_int *)0x1000B410)
#define D4_QWC      (*(volatile u_int *)0x1000B420)
#define D4_TADR     (*(volatile u_int *)0x1000B430)

/* DMA channel 5: from the IOP */
#define D5_CHCR     (*(volatile u_int *)0x1000C000)

/* DMA channel 8: from SPR */
#define D8_CHCR     (*(volatile u_int *)0x1000D000)
#define D8_MADR     (*(volatile u_int *)0x1000D010)
#define D8_QWC      (*(volatile u_int *)0x1000D020)
#define D8_SADR     (*(volatile u_int *)0x1000D080)

/* DMA channel 9: to SPR */
#define D9_CHCR     (*(volatile u_int *)0x1000D400)
#define D9_MADR     (*(volatile u_int *)0x1000D410)
#define D9_QWC      (*(volatile u_int *)0x1000D420)
#define D9_TADR     (*(volatile u_int *)0x1000D430)
#define D9_SADR     (*(volatile u_int *)0x1000D480)

/* DMA controller */
#define D_CTRL      (*(volatile u_int *)0x1000E000)
#define D_STAT      (*(volatile u_int *)0x1000E010)
#define D_PCR       (*(volatile u_int *)0x1000E020)
#define D_SQWC      (*(volatile u_int *)0x1000E030)
#define D_RBSR      (*(volatile u_int *)0x1000E040)
#define D_RBOR      (*(volatile u_int *)0x1000E050)
#define D_ENABLER   (*(volatile u_int *)0x1000F520)
#define D_ENABLEW   (*(volatile u_int *)0x1000F590)

/* Interrupt controller */
#define INTC_STAT   (*(volatile u_int *)0x1000F000)

/* Serial port (kernel debug output) */
#define SIO_ISR     (*(volatile u_int *)0x1000F130)
#define SIO_TXFIFO  (*(volatile u_char *)0x1000F180)

/* GS privileged registers */
#define GS_PMODE    (*(volatile u_long *)0x12000000)
#define GS_SMODE2   (*(volatile u_long *)0x12000020)
#define GS_DISPFB1  (*(volatile u_long *)0x12000070)
#define GS_DISPLAY1 (*(volatile u_long *)0x12000080)
#define GS_DISPFB2  (*(volatile u_long *)0x12000090)
#define GS_DISPLAY2 (*(volatile u_long *)0x120000A0)
#define GS_EXTDATA  (*(volatile u_long *)0x120000C0)
#define GS_BGCOLOR  (*(volatile u_long *)0x120000E0)
#define GS_CSR      (*(volatile u_long *)0x12001000)
#define GS_BUSDIR   (*(volatile u_long *)0x12001040)

/* The DMA environment sceDmaPutEnv packs into the registers. */
typedef struct sceDmaEnv {
    unsigned char sts;                  /* 0x00 */
    unsigned char std;                  /* 0x01 */
    unsigned char mfd;                  /* 0x02 */
    unsigned char rcycle;               /* 0x03 */
    unsigned short express;             /* 0x04 */
    unsigned short notify;              /* 0x06 */
    unsigned short sqwc;                /* 0x08 */
    unsigned short tqwc;                /* 0x0A */
    void *rbadr;                        /* 0x0C */
    unsigned int rbmsk;                 /* 0x10 */
} sceDmaEnv;

#endif /* GODHAND_EEREGS_H */
