/* include/godhand/sndTiming.h - the sound system's timing block at D_0076A790 (sn code at 0x375380..0x377BC8).
 *
 * A version name copied in at reset (func_00377BC8), the frame counter and transfer time of the
 * per-frame update (func_00375380), and the timing peaks kept by func_00375500.
 */
#ifndef GODHAND_SNDTIMING_H
#define GODHAND_SNDTIMING_H

/* The system volumes SdeSystemVolSet takes and SdeSystemVolGet returns. */
typedef struct SndSystemVol {
    short master[2];            /* 0x0 0..0x7F */
    short unk4;                 /* 0x4 */
    short sub[5];               /* 0x6 0..0x7F, sub[i] is scaled by master[(i + 1) & 1] */
} SndSystemVol;                 /* 0x10 */

/* Bits of SndTiming.lumpFlag. The two names are ours, and are for the nodes of kind 4 only:
 * ClearEventFlagsPending_375FA0 clears each and calls SeqNode_setSubByKind with kind 4 and
 * its mode.
 * Kind 1 has 0x1 and 0x2 (0x386D88, 0x386DA8), kind 2 has 0x4 and 0x8 (0x376E50, 0x376E70). */
#define SNDSYS_LUMP_KIND4_MODE1  0x10   /* 0x375FB8 */
#define SNDSYS_LUMP_KIND4_MODE2  0x20   /* 0x375FD8 */

typedef struct SndTiming {
    char name[14];              /* 0x00 */
    char unk0E[2];
    int frame;                  /* 0x10 */
    int unk14;                  /* 0x14 */
    char unk18[4];
    int unk1C;                  /* 0x1C */
    unsigned short random;      /* 0x20 SdeRndGet's state, 0xD37 at reset */
    unsigned short lumpFlag;    /* 0x22 SNDSYS_LUMP_*; name from Viewtiful Joe 2's debug info */
    unsigned char nKind1;       /* 0x24 live voices of kind 1 */
    unsigned char nKind2;       /* 0x25 kind 2 */
    unsigned char nKind4;       /* 0x26 kind 4 */
    unsigned char nTotal;       /* 0x27 */
    SndSystemVol vol;           /* 0x28 */
    short level[6];             /* 0x38 level[i + 1] = sub[i] times its master, 0..0x7F00; level[0] is 0 */
    char unk44[0x84 - 0x44];
    int unk84;                  /* 0x84 */
    char unk88[4];
    unsigned int time;          /* 0x8C */
    unsigned int timeMax;       /* 0x90 */
    unsigned int hblanks;       /* 0x94 */
    unsigned int hblanksMax;    /* 0x98 */
    unsigned int usec;          /* 0x9C */
    unsigned int usecMax;       /* 0xA0 */
    char unkA4[4];
    unsigned int unkA8;         /* 0xA8 */
    char unkAC[0x18];
} SndTiming;                    /* 0xC4 */

typedef char SndTiming_lumpFlag_check[((int)&((SndTiming *)0)->lumpFlag == 0x22) ? 1 : -1];
typedef char SndTiming_size_check[(sizeof(SndTiming) == 0xC4) ? 1 : -1];

extern SndTiming D_0076A790;

/* A halfword and its two bytes, the driver's SND_LH_W (Viewtiful Joe 2's debug info). */
typedef union SndHalf {
    short w;
    struct {
        unsigned char l;
        unsigned char h;
    } u;
} SndHalf;

/* Step the driver's random word; returns a random byte (00377fa0.c). */
int SdeRndGet(void);
/* Copy out the system volumes. */
void SdeSystemVolGet(SndSystemVol *dst);
/* Set the system volumes and each sub-volume's level, scaled by its master. */
void SdeSystemVolSet(SndSystemVol *vol);
/* Set the sound output mode. */
void SdeSystemOutModeSet(int mode);
/* Set reset flags from bits 0, 1 and 2 of f. */
void SdePlayVolReset(unsigned char f);
/* Per-frame sound update. */
void func_00375380(void);
/* Flush the transfer buffers and keep the timing peaks. */
void func_00375500(void);

extern SndSystemVol D_0076A7B8; /* D_0076A790.vol */

#endif /* GODHAND_SNDTIMING_H */
