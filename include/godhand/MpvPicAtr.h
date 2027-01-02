/* include/godhand/MpvPicAtr.h - the picture attributes of CRI libmpv (MPV).
 *
 * The 0x80-byte block an MPV handle keeps at 0x1D0. MPV_GetPicAtr copies it
 * out, and the Sofdec side keeps a copy in its work area and in each frame.
 * Field names are ours, from the Sofdec functions that read them; offsets
 * are exact.
 */
#ifndef GODHAND_MPVPICATR_H
#define GODHAND_MPVPICATR_H

typedef struct MpvPicAtr {
    int width;                  /* 0x00 */
    int height;                 /* 0x04 */
    int f08;                    /* 0x08 */
    int f0C;                    /* 0x0C */
    int rate;                   /* 0x10 */
    int ofs;                    /* 0x14 frame offset, also the channel */
    unsigned int picType;       /* 0x18 1 I, 2 P, 3 B */
    int drop;                   /* 0x1C */
    int hour;                   /* 0x20 the group of pictures' time code (mpvhdec_DecGscSj) */
    int min;                    /* 0x24 */
    int sec;                    /* 0x28 */
    int pic;                    /* 0x2C */
    int f30;                    /* 0x30 */
    int unk34;                  /* 0x34 sequence headers decoded (0x36A7E8) */
    int picStruct;              /* 0x38 1-2 field, 3 frame (SfdFrmInf.tail's, 0x354FBC); 3 at
                                 * first (0x36C180) */
    int unk3C;                  /* 0x3C 1 at first, as the next two (0x36C1BC) */
    int unk40;                  /* 0x40 */
    int unk44;                  /* 0x44 */
    int unk48;                  /* 0x48 the handle's bitRate (0x36ADF8) */
    int unk4C;                  /* 0x4C the handle's blocks (0x36AE00) */
    /* Two halfwords, 0xFFFF at first (sh 0x36C1D0, 0x36C1D4; lhu 0x354FEC, 0x354FF8). Unsigned is a
     * guess: with short, 7 words of sfmpv_DecodeFrm differ (of 171). */
    unsigned short unk50;       /* 0x50 */
    unsigned short unk52;       /* 0x52 */
    signed char f54;            /* 0x54 fields to repeat, the time code's fieldA (0x352DF8) */
    signed char progressive;    /* 0x55 SfdFrmInf.tail's (0x355004); -1 at first (0x36C1DC) */
    signed char unk56;          /* 0x56 */
    signed char f57;            /* 0x57 */
    signed char unk58;          /* 0x58 not 0: sfmpv_IsSkip gives the kept answer f16C (0x35329C);
                                 * sfmpv_SkipFrm sets that while it is 0 (0x35386C) */
    signed char unk59;          /* 0x59 the handle's unk2A4 (0x36AE08) */
    signed char unk5A;          /* 0x5A the handle's unk2B0 (0x36AE10) */
    signed char unk5B[0x65 - 0x5B]; /* 0x5B each cleared or set to -1 at first (0x36C1F0 to
                                     * 0x36C21C) */
    char unk65[3];
    /* 0x68 display order: an I or P picture's count in the group << 16 (0x36B390); for a B picture
     * that count less 1, << 16, and the B pictures since in the low half (0x36B3B0);
     * mpvhdec_DecGscSj clears it (0x36AED4) */
    int unk68;
    char unk6C[0x80 - 0x6C];
} MpvPicAtr;
typedef char MpvPicAtr_size_check[(sizeof(MpvPicAtr) == 0x80) ? 1 : -1];

#endif /* GODHAND_MPVPICATR_H */
