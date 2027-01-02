/* sn-2.95.3-136 matched TU. */
#include "godhand/cFont.h"
#include "godhand/cFontPkt.h"
#include "godhand/cMessDrawFontCode.h"
#include "godhand/cVecType.h"
#include "godhand/gsPacket.h"
#include "godhand/sceVu0.h"

#define FONT_SCREEN_H   448.0f          /* y is given for this screen height */

/* Queue the sprite of glyph id at (x, y, z), placed by the state's alignment bits and scaled by
 * its two scales, and return the scaled width. The glyph's texture bank (id's top four bits) is
 * uploaded first when another one is set up. Returns 0 when the sprite memory is full. */
__attribute__((section(".text.func_002A53A8")))
unsigned short func_002A53A8(cFont *self, unsigned short id, float x, float y, float z)
{
    int bank = id >> 12;
    unsigned int no;
    FontGlyphPkt *pkt;
    cFontTexSlot *slot;
    GsTex0 tex0;
    cFontGlyph *glyph;
    unsigned int cellW, cellH;
    unsigned int cols, row;
    unsigned int width;
    unsigned int u0, v0, u1, v1;
    float w, h;
    float x1, y1;
    float k;
    cVec pos0, pos1;
    sceVu0IVECTOR xy0, xy1;

    if (self->state.mode != bank) {
        func_002A4FD8(self, bank);
    }
    /* (char *), (FontGlyphPkt *): the types of func_002A4F30's definition */
    pkt = (FontGlyphPkt *)func_002A4F30((char *)self, sizeof(FontGlyphPkt));
    no = id & 0xFFF;
    if (pkt == 0) {
        return 0;
    }

    /* the texture and CLUT are where func_002A4FD8 put them; bit 0 of no picks the CLUT */
    tex0 = self->slot[self->state.mode].res->tex0;
    /* (long): retail adds in 64 bits (daddiu 0x2A5490) */
    tex0.TBP0 = (long)tex0.TBP0 + 0x3B00;
    tex0.CBP = 0x1CF0 | (no & 1);
    tex0.TCC = 1;
    /* (cFontGlyph *): the glyph words follow the info record */
    glyph = &((cFontGlyph *)(self->slot[bank].info + 1))[no];

    pkt->dmaTag = DMATAG_CNT | 8;
    pkt->vifFlush = 0x11000000;
    pkt->vifDirect = 0x50000008;
    pkt->envTag[0] = GIFTAG_NREG1 | 2;
    pkt->envTag[1] = GS_AD;
    /* (unsigned long *): the register's 64 bits; copied as a GsTex0, 13 words differ (of 318) */
    pkt->tex0.data = *(unsigned long *)&tex0;
    pkt->tex0.addr = GS_TEX0_1;
    pkt->tex1.data = 0x60;
    pkt->tex1.addr = GS_TEX1_1;

    slot = &self->slot[bank];
    cellW = slot->hC;
    cellH = slot->hE;
    cols = slot->h8 / cellW;
    width = func_002A4B20(self, id);
    /* two glyphs share a cell, one per CLUT */
    row = (no >> 1) / cols;
    u0 = (no >> 1) % cols * cellW + ((glyph->bits >> 8) & 0x3F);
    v0 = row * cellH;
    v1 = v0 + cellH;
    u1 = u0 + width;

    w = width * self->state.unk18;
    h = cellH * self->state.unk1C;
    if ((self->state.unk20 & CFONT_ALIGN_LEFT) == 0) {
        if (self->state.unk20 & CFONT_ALIGN_CENTER_X) {
            x -= w * 0.5f;
        } else if (self->state.unk20 & CFONT_ALIGN_RIGHT) {
            x -= w;
        }
    }
    if ((self->state.unk20 & CFONT_ALIGN_TOP) == 0) {
        if (self->state.unk20 & CFONT_ALIGN_CENTER_Y) {
            y -= h * 0.5f;
        } else if (self->state.unk20 & CFONT_ALIGN_BOTTOM) {
            y -= h;
        }
    }

    k = D_003C118C / FONT_SCREEN_H;
    x1 = x + w;
    y1 = (y + h) * k;
    y *= k;

    pkt->primTag[0] = 0x10AB400000008004;       /* PRIM: a textured, blended sprite with UV */
    pkt->primTag[1] = GS_AD;
    /* with cVec_set4 for the two corners, 322 for 318 instructions */
    pos0.x = x;
    pos0.y = y;
    pos0.z = z;
    pos0.w = 1.0f;
    pos1.x = x1;
    pos1.y = y1;
    pos1.z = z;
    pos1.w = 1.0f;
    sceVu0FTOI4Vector(xy0, &pos0);
    sceVu0FTOI4Vector(xy1, &pos1);
    xy0[0] += (GS_WINDOW_CENTER - D_003C1180 / 2) << 4;
    xy0[1] += D_00586B80 << 4;
    xy1[0] += (GS_WINDOW_CENTER - D_003C1180 / 2) << 4;
    xy1[1] += D_00586B80 << 4;

    pkt->uv0.data = GS_SET_UV((u0 << 4) + 8, (v0 << 4) + 8);
    pkt->uv0.addr = GS_UV;
    pkt->xyz0.data = GS_SET_XYZ(xy0[0], xy0[1], xy0[2] >> 4);
    pkt->xyz0.addr = GS_XYZ3;
    pkt->uv1.data = GS_SET_UV((u1 << 4) + 8, (v1 << 4) + 8);
    pkt->uv1.addr = GS_UV;
    pkt->xyz1.data = GS_SET_XYZ(xy1[0], xy1[1], xy1[2] >> 4);
    pkt->xyz1.addr = GS_XYZ2;

    return width * self->state.unk18;
}
