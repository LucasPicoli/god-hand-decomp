/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"

extern int ReturnK_Neg1_369FB0(void);
extern int sceMpegGetPicture(void *m, unsigned int addr, int mode);
extern int sceMpegGetPictureRAW8(void *m, unsigned int addr, int mode);

/* CRI Sofdec: header-chunk scan loop. */
#define SFHDR_F_HAS_INFO 0x20000   /* a chunk carried the 32 B info block */
#define SFHDR_INFO_SLOTS_OFFSET 0x48

typedef struct { unsigned char b[0x20]; } SfInfo32;

typedef struct SfInfoSrc {
    unsigned char unk0[8];
    int slot0Used;   /* 0x8 */
    int slot1Used;   /* 0xC */
} SfInfoSrc;



/* Parses chunks until fewer than 4 bytes remain or a chunk ends the header,
 * then copies the 32 B info block at +0x28 into the first free info slot. */
__attribute__((section(".text.MPSDEC_DecHdMpeg1")))
int MPSDEC_DecHdMpeg1(char *hdr, char *buf, int len, int *nread, unsigned int *flags)
{
    int used;
    unsigned int fl;
    int more;
    unsigned int prev;
    int slot;
    SfInfoSrc *src;

    while (len >= 4) {
        more = mpsdec_DecOneHd(hdr, buf, len, &used, &fl);
        prev = *flags;
        buf += used;
        len -= used;
        *nread += used;
        *flags = prev | fl;
        if (more == 0)
            break;
    }
    if (*flags & SFHDR_F_HAS_INFO) {
        src = (SfInfoSrc *)(hdr + 0x28);
        slot = 0;
        if (src->slot0Used == 0) {
            if (src->slot1Used != 0)
                slot = 1;
            else
                slot = 2;
        }
        *(SfInfo32 *)(hdr + slot * 0x20 + SFHDR_INFO_SLOTS_OFFSET) = *(SfInfo32 *)src;
    }
    return 0;
}

/* CRI Sofdec: decode one picture from the video-input buffer. */


#define SFD_MODE_RGB32   2        /* SftimHn.mode: decode to 32-bit RGB, else RAW8 */
#define SFD_ERR_BUSY     (-3)
#define MB_SIZE          16

/* Decodes the next picture into out->buf, sized from the frame setup in macroblocks. */
__attribute__((section(".text.SFMPVP_DecodeFrmSj")))
int SFMPVP_DecodeFrmSj(void *obj, void *a1, SfdOut *out, SftimHn *hn)
{
    SfdWork *w;
    SfdVidBlock *vid;
    SfdFrmCfg *cfg;
    int r;
    int nmb;
    int mode;

    if (SFMPVP_IsSceMpegUsed(hn) == 0)
        return ReturnK_Neg1_369FB0();
    w = hn->work;
    r = (int)func_00369FB8(obj, a1, out);
    vid = &w->vid;
    cfg = &w->cfg;
    viBufRestartDMA(&vid->vi);
    viBufAddDMA(&vid->vi);
    mode = hn->mode;
    vid->ctl.pending = 1;
    nmb = (cfg->maxW / MB_SIZE) * (cfg->maxH / MB_SIZE);
    /* (unsigned int): sceMpegGetPicture takes the address as an integer */
    if (mode == SFD_MODE_RGB32)
        sceMpegGetPicture(&vid->mpeg, (unsigned int)out->buf, nmb);
    else    /* (unsigned int): the same */
        sceMpegGetPictureRAW8(&vid->mpeg, (unsigned int)out->buf, nmb);
    vid->ctl.pending = 0;
    viBufStopDMA(&vid->vi);
    sfmpvp_ConsumePsc((char *)hn);
    if (vid->ctl.endPut != 0)
        return SFD_ERR_BUSY;
    return r;
}
