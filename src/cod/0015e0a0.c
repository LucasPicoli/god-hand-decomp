/* sn-2.95.3-136 */
#include "godhand/globals.h"

#include "godhand/tim2.h"
#include "godhand/gsLoadImage.h"

extern void func_0015E8B8(void *work, int psm, int tbp, int tbw, int w, int h, char *data);

/* Load the first picture of a TIM2 file (header at 0x10, or at 0x80 when the format byte is set): image at tbp, CLUT at cbp (16x16 for 8-bit images, 8x2 otherwise), and
 * build its TEX0 register in out. */
__attribute__((section(".text.func_0015E0A0")))
void func_0015E0A0(void *work, Tim2FileHdr *tim, int tbp, int cbp, GsTex0 *out)
{
    Tim2PicHdr *pic;
    int psm;
    int w;
    int h;
    int tbw;
    char *image;
    char *clut;

    if (tim->format == 0) {
        pic = (Tim2PicHdr *)(tim + 1);
    } else {
        pic = (Tim2PicHdr *)((char *)tim + 0x80);
    }
    psm = D_0041EE70[pic->imageType - 1];
    pic->tex0.PSM = psm;
    *out = pic->tex0;
    w = pic->width;
    image = (char *)pic + pic->headerSize;
    h = pic->height;
    tbw = Tim2CalcBufWidth(psm, w);
    out->TBP0 = tbp;
    out->TBW = tbw;
    out->TCC = 1;
    func_0015E510(work, psm, tbp, tbw, w, h, image);
    out->CPSM = 0;
    out->CSM = 0;
    out->CSA = 0;
    out->CLD = 1;
    out->CBP = cbp;
    clut = (char *)pic + pic->headerSize + pic->imageSize;
    if (pic->imageType == 5) {
        func_0015E8B8(work, 0, cbp, 1, 16, 16, clut);
    } else {
        func_0015E8B8(work, 0, cbp, 1, 8, 2, clut);
    }
}

/* Load the first picture of a TIM2 file: image at tbp, CLUT at cbp (16x16 for 8-bit images, 8x2 otherwise), and
 * build its TEX0 register in out. */
__attribute__((section(".text.func_0015E2E0")))
void func_0015E2E0(void *work, Tim2FileHdr *tim, int tbp, int cbp, GsTex0 *out)
{
    Tim2PicHdr *pic;
    int psm;
    int w;
    int h;
    int tbw;
    char *image;
    char *clut;

    pic = (Tim2PicHdr *)(tim + 1);
    psm = D_0041EE88[pic->imageType - 1];
    pic->tex0.PSM = psm;
    *out = pic->tex0;
    w = pic->width;
    image = (char *)pic + pic->headerSize;
    h = pic->height;
    tbw = Tim2CalcBufWidth(psm, w);
    out->TBP0 = tbp;
    out->TBW = tbw;
    out->TCC = 1;
    func_0015E708(work, psm, tbp, tbw, w, h, image);
    out->CPSM = 0;
    out->CSM = 0;
    out->CSA = 0;
    out->CLD = 1;
    out->CBP = cbp;
    clut = (char *)pic + pic->headerSize + pic->imageSize;
    if (pic->imageType == 5) {
        func_0015E8B8(work, 0, cbp, 1, 16, 16, clut);
    } else {
        func_0015E8B8(work, 0, cbp, 1, 8, 2, clut);
    }
}
