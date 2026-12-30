/* include/godhand/adxbObj.h - the ADXB decoder (CRI libadxe, code at 0x33C240..0x33E618 and
 * 0x340E90..0x341F00).
 *
 * One of the 16 at D_003E9D60 turns a stream into 16-bit samples in an output ring. The header
 * parsers fill the record and set the format id, ADXB_ExecHndl runs one decode step for it. A step
 * asks getwrfunc for the write position and room, decodes, and reports what it wrote to addwrfunc.
 * Field names are CRI's where the matched code had them, else ours; offsets are exact. A field
 * nobody has named yet stays as unkNNN.
 */
#ifndef GODHAND_ADXBOBJ_H
#define GODHAND_ADXBOBJ_H

#include "godhand/criSjIf.h"
#include "godhand/adxPd.h"

struct AdxPly;

#define ADXB_NUM            16

/* ADX_BASIC.fmttype, set by the header parser of each format */
#define ADXB_FMT_ADX        0       /* also a fresh decoder's value */
#define ADXB_FMT_WAV        1
#define ADXB_FMT_SPSD       2
#define ADXB_FMT_AIFF       3
#define ADXB_FMT_AU         4
#define ADXB_FMT_AHX        0xA
#define ADXB_FMT_AC3        0xF

/* ADX_BASIC.cdctype, how the samples of a WAV, SPSD, AIFF or AU stream are coded */
#define ADXB_CDC_PCM16      0
#define ADXB_CDC_PCM8       1
#define ADXB_CDC_4BIT       2       /* SPSD (0x33CF10) and WAV (0x33CF3C) */
#define ADXB_CDC_ULAW       2       /* AU (0x341ED0) */

/* The parameters ADXB_SetDefPrm gives a stream without a header */
#define ADXB_DEF_BPS        0x10        /* 16-bit samples */
#define ADXB_DEF_NCH        2
#define ADXB_DEF_BLKNSMPL   0x400       /* samples per block */
#define ADXB_DEF_SFREQ      48000
#define ADXB_DEF_TOTAL      0x7FFFFFFF  /* no end */
#define ADXB_DEF_BLKLEN     0x7F

#define AINF_PAN_DEFAULT    (-128)      /* no pan offset set */

/* The body of a WAV "fmt " chunk. */
typedef struct WavFmtChunk {
    Sint16 format;                      /* 0x00 */
    Sint16 channels;                    /* 0x02 */
    Sint32 rate;                        /* 0x04 */
    Sint32 bytesPerSec;                 /* 0x08 */
    Sint16 align;                       /* 0x0C */
    Sint16 bits;                        /* 0x0E */
} WavFmtChunk;

extern char *D_003EADA0;                /* "RIFF" */
extern char *D_003EADA4;                /* "data" */
/* Reads the header of the WAV file at ibuf into the decoder's fields, and the data's offset into
 * dlen; -1 when it isn't one the decoder takes. */
extern int ADX_DecodeInfoWav(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps,
                             Sint8 *blklen, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl,
                             Sint32 *blknsmpl, Sint16 *cdctype);

/* What one decode pass works on. */
typedef struct AdxDecPara {
    Sint8 *ibuf;                        /* 0x00 input data */
    Sint32 niblk;                       /* 0x04 input blocks; samples per channel for PCM */
    Sint32 nch;                         /* 0x08 channels */
    Sint32 blksize;                     /* 0x0C bytes per block */
    Sint32 blknsmpl;                    /* 0x10 samples per block */
    Sint16 *pcmbuf;                     /* 0x14 the output ring */
    Sint32 pcmbsize;                    /* 0x18 ring length in samples */
    Sint32 pcmbdist;                    /* 0x1C distance between the channels' rings, in samples */
    Sint32 wpos;                        /* 0x20 write position in samples */
    Sint32 nroom;                       /* 0x24 room in the ring, in samples */
    Sint32 lp_nsmpl;                    /* 0x28 samples to the end of the data or loop */
    Sint32 ndecsmpl;                    /* 0x2C */
} AdxDecPara;                           /* 0x30 */
typedef char AdxDecPara_size_check[sizeof(AdxDecPara) == 0x30 ? 1 : -1];
typedef char AdxDecPara_wpos_check[(int)&((AdxDecPara *)0)->wpos == 0x20 ? 1 : -1];

typedef Sint32 (*AdxbGetWrFn)(void *obj, Sint32 *wpos, Sint32 *nroom, Sint32 *lp_nsmpl);
typedef void (*AdxbAddWrFn)(void *obj, Sint32 ndeclen, Sint32 ndecsmpl);

/* declen: the input bytes since the last call; decbyte: the output bytes, all channels. */
typedef void (*AdxbDecCbFn)(Sint32 obj, Sint32 declen, Sint32 decbyte);

typedef struct ADX_BASIC {
    Sint16 used;                        /* 0x00 1 while the decoder is taken */
    Sint16 hdcdflag;                    /* 0x02 set to 1 by every header parser */
    Sint32 stat;                        /* 0x04 1 started, 2 decoding, 3 pass done */
    AdxDec *xpd;                        /* 0x08 the ADPCM block decoder */
    Sint8 code;                         /* 0x0C the header's encoding id */
    Sint8 bps;                          /* 0x0D bits per sample */
    Sint8 nch;                          /* 0x0E channels */
    Sint8 blklen;                       /* 0x0F bytes per block */
    Sint32 blknsmpl;                    /* 0x10 samples per block */
    Sint32 sfreq;                       /* 0x14 sample rate in Hz */
    Sint32 total_nsmpl;                 /* 0x18 total samples */
    Sint16 cof;                         /* 0x1C cutoff frequency */
    Sint16 rsv1;                        /* 0x1E */
    Sint32 lp_ins_nsmpl;                /* 0x20 the loop fields, all 0 without a loop */
    Sint16 nloop;                       /* 0x24 */
    Sint16 lp_type;                     /* 0x26 */
    Sint32 lp_spos;                     /* 0x28 */
    Sint32 lp_sofst;                    /* 0x2C */
    Sint32 lp_epos;                     /* 0x30 */
    Sint32 lp_eofst;                    /* 0x34 */
    Sint32 maxnch;                      /* 0x38 */
    Sint16 *pcmbuf;                     /* 0x3C the output ring */
    Sint32 pcmbsize;                    /* 0x40 ring length in samples */
    Sint32 pcmbdist;                    /* 0x44 distance between the channels' rings, in samples */
    AdxDecPara dp;                      /* 0x48 */
    AdxbGetWrFn getwrfunc;              /* 0x78 */
    void *getwrobj;                     /* 0x7C */
    AdxbAddWrFn addwrfunc;              /* 0x80 */
    void *addwrobj;                     /* 0x84 */
    Sint32 total_ndecsmpl;              /* 0x88 */
    Sint32 curwpos;                     /* 0x8C */
    Sint32 ndecsmpl;                    /* 0x90 samples per channel the last pass decoded */
    Sint32 ndeclen;                     /* 0x94 input bytes the last pass used */
    Sint16 fmttype;                     /* 0x98 ADXB_FMT_* */
    Sint16 defFmt;                      /* 0x9A nonzero: the format of a stream without a header */
    Sint16 cdctype;                     /* 0x9C ADXB_CDC_* */
    char unk9E[2];
    Sint16 k0;                          /* 0xA0 key of an encrypted stream; when k0, km and ka */
    Sint16 km;                          /* 0xA2 are 0, func_0033D090 loads the default from */
    Sint16 ka;                          /* 0xA4 D_003E9D54, D_003E9D56 and D_003E9D58 */
    Sint16 snapKey[3];                  /* 0xA6 ADXB_TakeSnapshot's copy of xpd's key values */
    Sint16 snapDly0[2];                 /* 0xAC and of its delay samples, see ADXPD_GetDly */
    Sint16 snapDly1[2];                 /* 0xB0 */
    Sint32 ahx;                         /* 0xB4 the AHX decoder, 0 without one */
    Sint32 ahxdecsmpl;                  /* 0xB8 set by ADXB_SetAhxDecSmpl */
    Sint32 ahxsvrfreq;                  /* 0xBC ahxdecsmpl / 0x60, an AHX block's samples */
    Sint32 ac3;                         /* 0xC0 the AC3 decoder, 0 without one */
    Sint32 ac3decsmpl;                  /* 0xC4 set by ADXB_SetAc3DecSmpl */
    Sint32 ac3svrfreq;                  /* 0xC8 ac3decsmpl / 0x600, an AC3 block's samples */
    Sint32 ainfLen;                     /* 0xCC size of the ADX AINF chunk, 0 without one */
    char ainf[16];                      /* 0xD0 AINF data id */
    Sint16 defOutVol;                   /* 0xE0 */
    Sint16 defPan[2];                   /* 0xE2 one per channel */
    char unkE6[0xE8 - 0xE6];
    void *pl2enc;                       /* 0xE8 the Dolby Pro Logic II encoder, 0 without one */
    Sint32 pl2posx;                     /* 0xEC the encoder's position, -127..127 each way; */
    Sint32 pl2posy;                     /* 0xF0 a new encoder gets it too (0x336C70) */
    Sint32 decCbLen;                    /* 0xF4 ndeclen at the last decCb call */
    Sint32 unkF8;                       /* 0xF8 cleared with decCbLen by ADXB_EntryData */
    AdxbDecCbFn decCb;                  /* 0xFC set: adxb_dec_cb_proc calls it after each step */
    Sint32 decCbObj;                    /* 0x100 its first argument */
} ADX_BASIC;                            /* 0x104 */
typedef char ADX_BASIC_size_check[sizeof(ADX_BASIC) == 0x104 ? 1 : -1];
typedef char ADX_BASIC_dp_check[(int)&((ADX_BASIC *)0)->dp == 0x48 ? 1 : -1];
typedef char ADX_BASIC_cdctype_check[(int)&((ADX_BASIC *)0)->cdctype == 0x9C ? 1 : -1];
typedef char ADX_BASIC_k0_check[(int)&((ADX_BASIC *)0)->k0 == 0xA0 ? 1 : -1];
typedef char ADX_BASIC_snapKey_check[(int)&((ADX_BASIC *)0)->snapKey == 0xA6 ? 1 : -1];
typedef char ADX_BASIC_ahxdecsmpl_check[(int)&((ADX_BASIC *)0)->ahxdecsmpl == 0xB8 ? 1 : -1];
typedef char ADX_BASIC_ac3decsmpl_check[(int)&((ADX_BASIC *)0)->ac3decsmpl == 0xC4 ? 1 : -1];
typedef char ADX_BASIC_ainfLen_check[(int)&((ADX_BASIC *)0)->ainfLen == 0xCC ? 1 : -1];
typedef char ADX_BASIC_pl2enc_check[(int)&((ADX_BASIC *)0)->pl2enc == 0xE8 ? 1 : -1];
typedef char ADX_BASIC_decCbLen_check[(int)&((ADX_BASIC *)0)->decCbLen == 0xF4 ? 1 : -1];

extern ADX_BASIC D_003E9D60[ADXB_NUM];

/* The default key of an encrypted stream. */
extern Sint16 D_003E9D54, D_003E9D56, D_003E9D58;
/* Makes the three key values from len characters of str. */
extern int SKG_GenerateKey(char *str, int len, Sint16 *k0, Sint16 *km, Sint16 *ka);
/* The sprintf format "%08X": the sample count as the string a key is generated from. */
extern char D_004568F8[];
/* Gives the key of a stream whose header has version ver and flags flags: zeros below version 4 or
 * with flags below 8, one generated from the sample count from 0x10, else the handle's own. Returns
 * 0. */
extern int func_0033D090(ADX_BASIC *adxb, Uint8 ver, Uint8 flags, Sint32 nsmpl, Sint16 *k0,
                         Sint16 *km, Sint16 *ka);

/* A free decoder for up to maxnch channels, its output ring set, or 0 when none is left. */
extern ADX_BASIC *ADXB_Create(int maxnch, Sint16 *pcmbuf, int pcmbsize, int pcmbdist);
/* The default getwrfunc: the write position and room of obj (an ADX_BASIC), and its ring. */
extern Sint32 func_0033C770(void *obj, Sint32 *wpos, Sint32 *nroom, Sint32 *lp_nsmpl);
/* Returns the decoder to the pool. */
extern void ADXB_Destroy(ADX_BASIC *self);
/* Sets the parameters of a stream without a header (ADXB_DEF_*, defFmt). */
extern void ADXB_SetDefPrm(ADX_BASIC *self);
/* Parses the header at p, in the first format whose check passes. Returns its size (1 for AC3), 0
 * when the parser can't read it, or a negative value on an error or an unknown format. */
extern int ADXB_DecodeHeader(ADX_BASIC *adxb, Sint8 *p, int len);
/* The checks ADXB_DecodeHeader makes in turn, after its own for ADX: 1 when ibuf starts a header of
 * that format. */
extern int ADXB_CheckSpsd(Sint8 *ibuf);
extern Sint32 func_0033E558(Sint8 *ibuf);               /* WAV */
extern Sint32 func_00340E90(Sint8 *ibuf);               /* AIFF */
extern Sint32 ADXB_CheckAu(Sint8 *ibuf);
extern int ADXB_CheckAc3(Sint8 *ibuf);
/* The parsers it calls. */
extern int ADXB_DecodeHeaderAdx(ADX_BASIC *adxb, Sint8 *ibuf, Sint32 ibuflen);
extern Sint32 ADXB_DecodeHeaderSpsd(ADX_BASIC *adxb, Sint8 *ibuf, Sint32 ibuflen);
extern Sint32 ADXB_DecodeHeaderWav(ADX_BASIC *adxb, Sint8 *ibuf, Sint32 ibuflen);
extern Sint32 ADXB_DecodeHeaderAiff(ADX_BASIC *adxb, Sint8 *ibuf, Sint32 ibuflen);
extern Sint32 ADXB_DecodeHeaderAu(ADX_BASIC *adxb, Sint8 *ibuf, Sint32 ibuflen);
extern int ADXB_DecodeHeaderAc3(ADX_BASIC *adxb, Sint8 *ibuf, Sint32 ibuflen);
extern void adxb_ResetAinf(ADX_BASIC *self);
/* The default addwrfunc: adds ndecsmpl to obj's (an ADX_BASIC) write position and total. */
extern void adxb_DefAddWr(void *obj, Sint32 ndeclen, Sint32 ndecsmpl);
/* Frees a decoder whose pass is done (stat 3) for the next one. */
extern void ADXB_Reset(ADX_BASIC *adxb);
/* Gives the next pass its input: len bytes at p. */
extern void ADXB_EntryData(ADX_BASIC *adxb, Sint8 *p, int len);
/* Stops the pass and the block decoder, and resets the Pro Logic II encoder. */
extern void ADXB_Stop(ADX_BASIC *adxb);
/* 4 for ADXB_CDC_4BIT SPSD and WAV, 8 for ADXB_CDC_PCM8 SPSD, else 16: also for ADX and for 8-bit
 * WAV, AIFF and AU. */
extern Sint32 ADXB_GetOutBps(ADX_BASIC *b);
/* Channels of the output: 2 for mono with a Pro Logic II encoder. -1 without a decoder. */
extern int func_0033CE98(ADX_BASIC *adxb);

/* Accessors, named by the offset they read or set. */
extern void Obj33C8_SetFields_78_7C(ADX_BASIC *self, AdxbGetWrFn getwrfunc, void *getwrobj);
extern int Obj33C8_GetShort_98(ADX_BASIC *self);
extern int Obj33C8_GetField_14(ADX_BASIC *self);
extern int Obj33C8_GetByte_D(ADX_BASIC *self);
extern int Obj33C8_GetField_10(ADX_BASIC *self);
extern int Obj33C8_GetField_18(ADX_BASIC *self);
extern int Obj33C8_GetShort_24(ADX_BASIC *self);
extern int Obj33C8_GetField_28(ADX_BASIC *self);
extern int Obj33C8_GetField_2C_OrZeroIfNull(ADX_BASIC *self);
extern int Obj33C8_GetField_30(ADX_BASIC *self);
extern int Obj33C8_GetField_34(ADX_BASIC *self);

/* Keeps the block decoder's key values and delay samples. */
extern void ADXB_TakeSnapshot(ADX_BASIC *self);
/* Puts the key values and delay samples ADXB_TakeSnapshot kept back into the block decoder. */
extern void ADXB_RestoreSnapshot(ADX_BASIC *self);

/* The hooks of the optional decoders. func_003B9998 sets the three AC3 ones,
 * ADXT_AttachDolbyProLogicII the three of the Pro Logic II encoder. Nothing sets the AHX one. */
extern void (*D_003CF9EC)(ADX_BASIC *adxb, int sfreq);          /* set the encoder's sample rate */
extern void (*D_003E9D18)(int ac3, int sj);                     /* set the AC3 input joint */
extern void (*D_003E9D1C)(int ac3);                             /* the AC3 input has ended */
extern void (*D_003E9D20)(ADX_BASIC *adxb);                     /* AC3 decode step */
extern void (*D_003E9D30)(ADX_BASIC *adxb);                     /* AHX decode step */
extern void (*D_003E9D4C)(ADX_BASIC *adxb, short smpl, short *l, short *r); /* encode a sample */
extern void (*D_003E9D50)(ADX_BASIC *adxb);                     /* reset the encoder */

extern void AC3LINK_SetInSj(int ac3, int sj);
extern void func_003B9D30(int ac3);
extern void AC3LINK_ExecOneAc3(ADX_BASIC *adxb);
/* Stops the AC3 decoder of an ADXT handle. */
extern void AC3LINK_StopAc3(struct AdxPly *adxt);
/* Call the first two hooks when the stream has an AC3 decoder. func_0033C428 and func_0033C4E8 are
 * the AHX ones, for D_003E9D24 and D_003E9D2C. */
extern void func_0033C240(ADX_BASIC *adxb, int sj);
extern void func_0033C290(ADX_BASIC *adxb);
extern void func_0033C428(ADX_BASIC *adxb);
extern void func_0033C4E8(ADX_BASIC *adxb);

extern void PL2LINK_Encode(ADX_BASIC *adxb, short smpl, short *l, short *r);
extern void Forward3406D0_336E20(ADX_BASIC *adxb);
extern void Forward340A20_336E58(ADX_BASIC *adxb, int sfreq);

/* The Pro Logic II encoder of ADX_BASIC.pl2enc. func_00340538 creates one in a buffer, 0 when it
 * can't. */
extern void *func_00340538(int buf, int size);
extern void PL2ENC_SetPos(void *enc, int x, int y);
extern void PL2ENC_Reset(void *enc);
extern void PL2ENC_Encode(void *enc, short smpl, short *l, short *r);
extern void PL2ENC_SetFrequency(void *enc, int sfreq);
/* The same without the lock the PL2ENC_ ones take. */
extern void pl2enc_SetFrequency(char *obj, int rate);
extern void pl2enc_Reset(void *enc);
/* Clears an encoder (0x2C bytes). */
extern void Forward3A52F0_3406B0(void *enc);
/* Set the encoder's error callback and the first argument it is called with, with and without the
 * lock. */
extern void PL2ENC_SetCbErr(void (*fn)(int obj, int msg), int obj);
extern void Obj0000_Set_D_003EC454_D_003EC458_340438(void (*func)(int obj, int msg), int obj);

/* One decode step of a stream, by its format. */
extern void ADXB_ExecHndl(ADX_BASIC *adx);
extern void ADXB_ExecOneAdx(ADX_BASIC *adx);
extern void ADXB_ExecOneAhx(ADX_BASIC *adxb);
extern void ADXB_ExecOneAc3(ADX_BASIC *adxb);
extern void func_0033DBD8(ADX_BASIC *adxb);             /* SPSD */
extern void ADXB_ExecOneWav(ADX_BASIC *adxb);
extern void ADXB_ExecOneAiff(ADX_BASIC *adxb);
extern void ADXB_ExecOneAu(ADX_BASIC *adxb);
/* Calls decCb with what the step decoded. */
extern void adxb_dec_cb_proc(ADX_BASIC *adxb);

/* The steps of each sample coding. */
extern void func_0033E0A8(ADX_BASIC *adxb);             /* WAV, 16-bit */
extern void ADXB_ExecOneWav8(ADX_BASIC *adxb);
extern void ADXB_ExecOneWav4(ADX_BASIC *adxb);
extern void AdxDecodeSwapCopy(ADX_BASIC *adxb);         /* AIFF, 16-bit big-endian */
extern void func_003412D8(ADX_BASIC *adxb);             /* AIFF, 8-bit */
extern void func_00341A00(ADX_BASIC *adxb);             /* AU, 16-bit big-endian */
extern void func_00341B98(ADX_BASIC *adxb);             /* AU, 8-bit */
extern void ADXB_ExecOneAuUlaw(ADX_BASIC *adxb);

/* Starts the block decoder on as many blocks as the input, the ring and the data's end allow. */
extern void ADXB_EvokeDecode(ADX_BASIC *b);
/* Start it on nblk blocks per channel: stereo, mono for the Pro Logic II encoder, and mono. */
extern void ADXB_EvokeExpandSte(ADX_BASIC *adxb, Sint32 nblk);
extern void ADXB_EvokeExpandPl2(ADX_BASIC *adxb, Sint32 nblk);
extern void ADXB_EvokeExpandMono(ADX_BASIC *adxb, Sint32 nblk);
/* Counts what the blocks gave (ndecsmpl, ndeclen) and wraps the ring's overhang to its start. */
extern void ADXB_EndDecode(ADX_BASIC *adx);
/* Copy the ring's overhang back to its start: both channels, or one. */
extern void ADXB_CopyExtraBufSte(Sint16 *obuf, Sint32 obsize, Sint32 obdist, Sint32 nxsmpl);
extern void ADXB_CopyExtraBufMono(short *a0, int a1, int a2, int a3);

#endif
