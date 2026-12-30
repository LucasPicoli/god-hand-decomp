/* sn-2.95.3-136 matched TU. */
#include "godhand/cFont.h"
#include "godhand/cFontPkt.h"
#include "godhand/gsLoadImage.h"

/* Build the packet that uploads the image and CLUT of the texture in slotIdx to GS memory (the
 * image 0x3B00 blocks on, the CLUT at 0x1CF0) and sets the registers to draw with it, then record
 * slotIdx in the state's mode. Does nothing when the sprite memory is full. */
__attribute__((section(".text.func_002A4FD8")))
void func_002A4FD8(cFont *self, int slotIdx)
{
    FontTexPkt *pkt;
    cFontTexRes *res;
    cFontTexEnt *image;
    cFontTexEnt *clut;
    TexUpRegs *s;
    GsTex0 tex0;

    /* (char *), (FontTexPkt *): the types of func_002A4F30's definition */
    pkt = (FontTexPkt *)func_002A4F30((char *)self, sizeof(FontTexPkt));
    if (pkt == 0) {
        return;
    }

    res = self->slot[slotIdx].res;
    /* (char *), (cFontTexEnt *): the lists are byte offsets from the resource */
    image = (cFontTexEnt *)((char *)res + res->offA);
    /* the same casts */
    clut = (cFontTexEnt *)((char *)res + res->offB);

    /* imageTagLo starts the image's GIF tag: the ref tag sends it and the pixels after it */
    s = (TexUpRegs *)image->addr;
    pkt->image.dmaTag = 0x10000005;
    pkt->image.vifFlush = 0x11000000;
    pkt->image.vifDirect = 0x50000005;
    pkt->image.u.qw[0] = s->qw[0];
    pkt->image.u.r.gifTag[0] = 0x1000000000008004;
    pkt->image.u.qw[1] = s->qw[1];
    pkt->image.u.r.bitbltbufDst += 0x3B00;
    pkt->image.u.qw[2] = s->qw[2];
    pkt->image.u.qw[3] = s->qw[3];
    pkt->image.u.qw[4] = s->qw[4];
    /* (unsigned int), (unsigned long): the DMA tag holds the address as 28 bits from bit 32 */
    pkt->image.refTag = ((s->r.imageTagLo & 0x7FFF) + 1) | 0x30000000 |
                        ((unsigned long)((unsigned int)&s->r.imageTagLo & 0x0FFFFFFF) << 32);
    pkt->image.vifFlushImage = 0x11000000;
    pkt->image.vifDirectImage = ((s->r.imageTagLo & 0x7FFF) + 1) | 0x50000000;
    pkt->image.endTag = 0x10000002;
    pkt->image.endVifFlush = 0;
    pkt->image.endVifDirect = 0x50000002;
    pkt->image.endGifTag[0] = 0x1000000000008001;
    pkt->image.endGifTag[1] = GS_AD;
    pkt->image.texflush.data = GS_TEXFLUSH_DATA;
    pkt->image.texflush.addr = GS_TEXFLUSH;

    s = (TexUpRegs *)clut->addr;
    pkt->clut.dmaTag = 0x10000005;
    pkt->clut.vifFlush = 0x11000000;
    pkt->clut.vifDirect = 0x50000005;
    pkt->clut.u.qw[0] = s->qw[0];
    pkt->clut.u.r.gifTag[0] = 0x1000000000008004;
    pkt->clut.u.qw[1] = s->qw[1];
    pkt->clut.u.r.bitbltbufDst = 0x1CF0;
    pkt->clut.u.qw[2] = s->qw[2];
    pkt->clut.u.qw[3] = s->qw[3];
    pkt->clut.u.qw[4] = s->qw[4];
    /* (unsigned int), (unsigned long): the DMA tag holds the address as 28 bits from bit 32 */
    pkt->clut.refTag = ((s->r.imageTagLo & 0x7FFF) + 1) | 0x30000000 |
                       ((unsigned long)((unsigned int)&s->r.imageTagLo & 0x0FFFFFFF) << 32);
    pkt->clut.vifFlushImage = 0x11000000;
    pkt->clut.vifDirectImage = ((s->r.imageTagLo & 0x7FFF) + 1) | 0x50000000;
    pkt->clut.endTag = 0x10000002;
    pkt->clut.endVifFlush = 0;
    pkt->clut.endVifDirect = 0x50000002;
    pkt->clut.endGifTag[0] = 0x1000000000008001;
    pkt->clut.endGifTag[1] = GS_AD;
    pkt->clut.texflush.data = GS_TEXFLUSH_DATA;
    pkt->clut.texflush.addr = GS_TEXFLUSH;

    tex0 = res->tex0;
    /* (long): retail adds in 64 bits (daddiu 0x2A51FC) */
    tex0.TBP0 = (long)tex0.TBP0 + 0x3B00;
    tex0.CBP = 0x1CF0;
    tex0.TCC = 1;

    pkt->dmaTag = 0x10000007;
    pkt->vifFlush = 0x11000000;
    pkt->vifDirect = 0x50000007;
    pkt->gifTag[0] = 0x1000000000008006;
    pkt->gifTag[1] = GS_AD;
    pkt->texflush.data = GS_TEXFLUSH_DATA;
    pkt->texflush.addr = GS_TEXFLUSH;
    pkt->alpha.data = GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    pkt->alpha.addr = GS_ALPHA_1;
    pkt->test.data = GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, GS_ZTST_ALWAYS);
    pkt->test.addr = GS_TEST_1;
    pkt->clamp.data = 0;
    pkt->clamp.addr = GS_CLAMP_1;
    pkt->tex0 = tex0;
    pkt->tex0Addr = GS_TEX0_1;
    pkt->tex1.data = 0;
    pkt->tex1.addr = GS_TEX1_1;

    self->state.mode = slotIdx;
}
