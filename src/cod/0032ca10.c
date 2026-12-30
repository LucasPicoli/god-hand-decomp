/* cygnus-2.96 matched TU. */

#include "godhand/sfxlib.h"
#include "godhand/criFs.h"
#include "godhand/globals.h"
#include "godhand/iopReq.h"
#include "godhand/criStm.h"
#include "godhand/libcdvd.h"

extern int Obj0000_Get_D_003EE34C_35FC28(void);
extern void ADXPS2_PrintfWarn(char *fmt, ...);
extern void dvci_conv_fname(char *name, char *dir);

/* cygnus-2.96: Sfx_buildFrameRecord, builds the frame info block and the output frame record for a picture
 * source, then calls the stream's frame callback. */

typedef struct FrmRec {
    int unk0;                           /* 0x00 */
    char *y_ptr;                        /* 0x04 */
    int width;                          /* 0x08 */
    int height;                         /* 0x0C */
    int stride;                         /* 0x10 */
    char pad14[0x5C];
} FrmRec;

extern void sfxcnv_MakeCftSrcBuf(SfxHn *sfx, SfxInf *src, SfxPlaneInf *inf);

/* Pointer locals for the plane cursors are required: they make gcc form one address pseudo each. */
__attribute__((section(".text.Sfx_buildFrameRecord")))
void Sfx_buildFrameRecord(SfxHn *sfx, SfxInf *src, SfxTbl *frmsrc)
{
    SfxPlaneInf inf;
    FrmRec frm;
    FrmTim tim;
    char **yp;
    char **up;
    char **vp;
    char **fp;
    int half;

    sfxcnv_MakeCftSrcBuf(sfx, src, &inf);
    yp = &inf.y_ptr;
    up = &inf.u_ptr;
    vp = &inf.v_ptr;
    fp = &frm.y_ptr;
    switch (src->kind) {
    case 3:
        half = inf.y_height * inf.y_pitch / 2;
        *yp += half;
        *up += half / 2;
        *vp += half / 2;
        frm.width = frmsrc->ent[0].width;
        frm.height = frmsrc->ent[0].height;
        *fp = frmsrc->ent[0].buf;
        if (sfx->outPitch != 0)
            frm.stride = sfx->outPitch;
        else
            frm.stride = inf.y_width << 2;
        break;
    case 1:
    case 2:
        *fp = frmsrc->ent[0].buf;
        frm.width = frmsrc->ent[0].width;
        frm.height = frmsrc->ent[0].height;
        if (sfx->outPitch == 0)
            frm.stride = inf.y_width << 2;
        else
            frm.stride = sfx->outPitch;
        break;
    default:
        SFXLIB_Error(sfx, src, D_00459F60);
    }
    if (Obj0000_Get_D_003EE34C_35FC28() == 1)
        tim.time = (int)sfx->unk38;    /* cast: the word is a pointer to the table builders */
    else
        tim.time = 0;
    if (sfx->cbfn2 != 0)
        sfx->cbfn2(&inf, &frm, &tim);
}

/* cygnus-2.96: search_fstate, resolves every file named in a file-list table on the disc. Each hit
 * overwrites the entry's (lsn, size) pair; the history ring gets a progress code per step. Returns
 * the number resolved and reports the failures through the log. */


extern LineTable D_003D9DC0;

__attribute__((section(".text.search_fstate")))
int search_fstate(char *tbl, int num)
{
    sceCdlFILE info;
    int fail = 0;
    int ok = 0;
    int i;
    char *name;

    for (i = 0; i < num; i++) {
        name = tbl + ((D_003D9DC0.nmax << 3) + (D_003D9DC0.width * i + i));
        if (name[0] == 0)
            continue;
        dvci_conv_fname(name, D_003D9EE8);
        SRD_SetHistory(0x9400);
        while (sceCdSync(1) == 1)
            ;
        SRD_SetHistory(0x9401);
        SRD_SetHistory(0x9500);
        if (dvCiCdSearchFile(&info, D_003D9EE8) == 1) {
            SRD_SetHistory(0x9501);
            ok++;
            ((int *)tbl)[i * 2] = info.lsn;
            ((int *)tbl)[i * 2 + 1] = info.size;
            ADXPS2_PrintfWarn(D_004544F8, name);
        } else {
            SRD_SetHistory(0x9502);
            fail++;
            ADXPS2_PrintfWarn(D_00454510, name);
        }
    }
    ADXPS2_PrintfWarn(D_00454528, ok);
    if (fail > 0)
        ADXPS2_PrintfErr(D_00454540, 10);
    return ok;
}
