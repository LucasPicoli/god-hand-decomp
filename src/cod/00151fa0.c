/* sn-2.95.3-136 matched TU. */
#include "godhand/GsImageObj.h"
#include "godhand/gameWork.h"
#include "godhand/texBank.h"
#include "godhand/tim2.h"

/* Point the TEX0 value t at an image at tbp, bw wide, and a CLUT at cbp. The helper is our guess:
 * the same steps are in func_00151990. */
static __inline__ void setTex0(GsTex0 *t, unsigned int tbp, int bw, unsigned int cbp)
{
    t->TBP0 = tbp;
    t->TBW = bw;
    t->TCC = 1;
    t->CPSM = GS_PSM_CT32;
    t->CSM = 0;
    t->CSA = 0;
    t->CLD = 1;
    t->CBP = cbp;
}

/* Loads the pack's pictures into the texture bank: queues the upload of their one image to *tbpp,
 * then adds each picture's TEX0 to the table and queues the upload of its CLUT, 16x16 for an
 * 8-bit picture and 8x8 for the others. Moves *tbpp and *cbpp past what is queued. The format in
 * each picture's own TEX0 is set as well. There is no test for a pack without pictures. */
__attribute__((section(".text.func_00151FA0")))
void func_00151FA0(TexBankData *bank, Tim2Pack *pack, unsigned int *tbpp, unsigned int *cbpp,
                   int type)
{
    int *ofs = pack->ofs;
    Tim2FileHdr *tim;
    Tim2PicHdr *pic;
    unsigned int num;
    unsigned int tbp;
    unsigned int cbp;
    unsigned char n;
    unsigned char i;
    int psm;
    int image;
    int clut;
    int next;
    GsTex0 t;

    num = pack->num;
    /* (int): an offset plus the pack's address, added in this order (0x151FF4, 0x15207C); as
     * (char *)pack + ofs[0], 2 words differ (of 199). The upload packets take addresses. */
    tim = (Tim2FileHdr *)(ofs[0] + (int)pack);
    image = (int)tim + num * TIM2PACK_HEAD_SIZE;    /* (int): as above */
    tbp = *tbpp;
    cbp = *cbpp;
    func_00151168(&bank->images, image, GS_PSM_T4, tbp, 2, 0x80, pack->imageSize / 0x2000 * 0x80,
                  0, type);
    i = 0;
    n = num;
    bank->imageNum++;
    next = image + pack->imageSize;
    do {
        tim = (Tim2FileHdr *)(ofs[i] + (int)pack);  /* (int): as above */
        pic = (Tim2PicHdr *)(tim + 1);      /* the cast: the picture follows the header */
        psm = D_0041ED98[pic->imageType - 1];
        t = pic->tex0;
        t.PSM = psm;
        pic->tex0 = t;
        setTex0(&t, tbp, Tim2CalcBufWidth(psm, pic->width), cbp);
        clut = next;
        next += pic->clutSize;
        if (pic->imageType == 5) {
            func_00150F68(&bank->images, clut, GS_PSM_CT32, cbp, 1, 16, 16, 0, type);
        } else {
            func_00150F68(&bank->images, clut, GS_PSM_CT32, cbp, 1, 8, 8, 0, type);
        }
        bank->clutNum++;
        i++;
        cbp += 4;
        n--;
        bank->tex0[bank->tex0Num][D_007474A0.frame & 1] = t;
        bank->tex0Num++;
        tbp += pic->imageSize >> 8;
    } while (n != 0);
    *tbpp = tbp;
    *cbpp = cbp;
}
