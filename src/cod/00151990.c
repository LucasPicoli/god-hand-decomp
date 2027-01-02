/* sn-2.95.3-136 matched TU. */
#include "godhand/GsImageObj.h"
#include "godhand/gameWork.h"
#include "godhand/texBank.h"
#include "godhand/tim2.h"

/* Point the TEX0 value t at an image at tbp, bw wide, and a CLUT at cbp, and add it to the bank's
 * table, in this frame's half of the double buffers. */
static __inline__ void TexBank_addTex0(TexBankData *bank, GsTex0 *t, unsigned int tbp, int bw,
                                       unsigned int cbp)
{
    t->TBP0 = tbp;
    t->TBW = bw;
    t->TCC = 1;
    t->CPSM = GS_PSM_CT32;
    t->CSM = 0;
    t->CSA = 0;
    t->CLD = 1;
    t->CBP = cbp;
    bank->tex0[bank->tex0Num][D_007474A0.frame & 1] = *t;
    bank->tex0Num++;
}

/* Queue the upload of a 32-bit CLUT of size bytes: 8x2 for 16 colours, else 16x16. A helper
 * called twice is our guess: retail sets the 16x16 upload up once for an 8-bit image and once for
 * the others (0x151BC4, 0x151BE8). With one call and the size picked first, func_00151990 is 198
 * for 203 instructions. */
static __inline__ void TexBank_addClut(TexBankData *bank, int clut, int cbp, unsigned int size,
                                       int type)
{
    if (size != 0x40)
        func_00150F68(&bank->images, clut, GS_PSM_CT32, cbp, 1, 16, 16, 0, type);
    else
        func_00150F68(&bank->images, clut, GS_PSM_CT32, cbp, 1, 8, 2, 0, type);
}

/* Loads every picture of the TIM2 file tim into the texture bank: adds its TEX0 to the table with
 * the image at *tbpp and the CLUT at *cbpp, queues the uploads of both, and moves *tbpp and *cbpp
 * past them. bank is const as a C++ member function's this would be: retail's order at 0x151B90
 * takes the reload of bank for a read that no store can change. Without it: "2 words differ (of
 * 203)". */
__attribute__((section(".text.func_00151990")))
void func_00151990(TexBankData *const bank, Tim2FileHdr *tim, unsigned int *tbpp,
                   unsigned int *cbpp, int type)
{
    unsigned int tbp;
    unsigned int cbp;
    Tim2PicHdr *pic;
    unsigned int n;
    unsigned int i;
    int psm;
    int width;
    int height;
    int bw;
    int image;
    int clut;
    GsTex0 t;

    if (tim->format == 0)
        pic = (Tim2PicHdr *)(tim + 1);      /* the casts: the pictures follow the header at 0x10 */
    else
        pic = (Tim2PicHdr *)(tim + 8);      /* or at 0x80 */
    n = tim->pictures;
    tbp = *tbpp;
    cbp = *cbpp;
    for (i = 0; i < n; i++) {
        psm = D_0041ED68[pic->imageType - 1];
        width = pic->width;
        image = (int)pic + pic->headerSize;     /* (int): the upload packets take addresses */
        pic->tex0.PSM = psm;
        height = pic->height;
        t = pic->tex0;
        bw = Tim2CalcBufWidth(psm, width);
        clut = (int)pic + pic->headerSize + pic->imageSize;     /* (int): as above */
        TexBank_addTex0(bank, &t, tbp, bw, cbp);
        func_00150F68(&bank->images, image, psm, tbp, bw, width, height, 0, type);
        bank->imageNum++;
        if (pic->imageType == 5)
            TexBank_addClut(bank, clut, cbp, 0x400, type);
        else
            TexBank_addClut(bank, clut, cbp, pic->clutSize, type);
        cbp += 4;
        bank->clutNum++;
        tbp += pic->imageSize >> 8;
        pic = (Tim2PicHdr *)&pic->mip1;     /* retail steps 0x30 (0x151C6C), not totalSize */
    }
    *tbpp = tbp;
    *cbpp = cbp;
}

/* Loads the one picture of the TIM2 file tim into the texture bank like func_00151990, but with the
 * formats of the other table and its image uploaded at half width. */
__attribute__((section(".text.func_00151CC0")))
void func_00151CC0(TexBankData *bank, Tim2FileHdr *tim, unsigned int *tbpp, unsigned int *cbpp,
                   int type)
{
    Tim2PicHdr *pic = (Tim2PicHdr *)(tim + 1);  /* the cast: the picture follows the header */
    int psm = D_0041ED80[pic->imageType - 1];
    unsigned int tbp;
    unsigned int cbp;
    int width;
    int height;
    int bw;
    int image;
    int clut;
    GsTex0 t;

    tbp = *tbpp;
    cbp = *cbpp;
    pic->tex0.PSM = psm;
    width = pic->width;
    height = pic->height;
    image = (int)pic + pic->headerSize;     /* (int): the upload packets take addresses */
    t = pic->tex0;
    bw = Tim2CalcBufWidth(psm, width);
    clut = (int)pic + pic->headerSize + pic->imageSize;     /* (int): as above */
    TexBank_addTex0(bank, &t, tbp, bw, cbp);
    func_00151168(&bank->images, image, psm, tbp, bw, width, height, 0, type);
    bank->imageNum++;
    if (pic->imageType == 5)
        TexBank_addClut(bank, clut, cbp, 0x400, type);
    else
        TexBank_addClut(bank, clut, cbp, pic->clutSize, type);
    cbp += 4;
    bank->clutNum++;
    tbp += pic->imageSize >> 8;
    *tbpp = tbp;
    *cbpp = cbp;
}
