/* sn-2.95.3-136 matched TU. */
/* The end-of-frame display: it sets the screen settings and builds the GS packet at D_00752D80 that
 * draws the image at FILTER_WORK_BP into the buffer at D_003C3CC8. */
#include "godhand/cFilterTag.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/gsPacket.h"
#include "godhand/libgraph.h"
#include "godhand/vblank.h"

/* Macros, not functions: they advance p, and they read their globals where they are used. */

/* Has both contexts of one buffer offset for the field, through the uncached accelerated segment
 * (0x30000000). The local is our guess: retail loads the constant before the buffer branch, into s1
 * (0x30B95C) and s0 (0x30C3E4); written into the ORs, 488 words differ (of 1163). The
 * (unsigned int) casts OR the segment bits into the address, and the outer casts give the result
 * back the type the callee takes. */
#define SET_HALF_OFFSETS(odd, halfoff)                                                             \
{                                                                                                  \
    unsigned int uncached = 0x30000000;                                                            \
                                                                                                   \
    if (odd) {                                                                                     \
        sceGsSetHalfOffset((sceGsDrawEnv1 *)((unsigned int)&D_007474A0.db.draw1b | uncached),      \
                           GS_WINDOW_CENTER, GS_WINDOW_CENTER, halfoff);                           \
        func_003960D0((sceGsDrawEnv2 *)((unsigned int)&D_007474A0.db.draw2b | uncached),           \
                      GS_WINDOW_CENTER, GS_WINDOW_CENTER, halfoff);                                \
    } else {                                                                                       \
        sceGsSetHalfOffset((sceGsDrawEnv1 *)((unsigned int)&D_007474A0.db.draw1 | uncached),       \
                           GS_WINDOW_CENTER, GS_WINDOW_CENTER, halfoff);                           \
        func_003960D0((sceGsDrawEnv2 *)((unsigned int)&D_007474A0.db.draw2 | uncached),            \
                      GS_WINDOW_CENTER, GS_WINDOW_CENTER, halfoff);                                \
    }                                                                                              \
}

/* The register writes every pass starts from: draw into the buffer at D_003C3CC8, width pixels
 * wide, from the texture at FILTER_WORK_BP, 512 by 2^th, as textured sprites in context 2. */
#define ADD_DRAW_REGS(width, th)                                                                   \
{                                                                                                  \
    *p++ = GS_SET_FRAME(D_003C3CC8, (width) / 64, D_003C3CC9, 0);                                  \
    *p++ = GS_FRAME_2;                                                                             \
    *p++ = 0;                                                                                      \
    *p++ = GS_TEXFLUSH;                                                                            \
    *p++ = 0;                                                                                      \
    *p++ = GS_TEX1_2;                                                                              \
    *p++ = 0;                                                                                      \
    *p++ = GS_PABE;                                                                                \
    *p++ = GS_SET_ALPHA(1, 2, 2, 0, 0x80);                                                         \
    *p++ = GS_ALPHA_2;                                                                             \
    *p++ = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);                                       \
    *p++ = GS_TEST_2;                                                                              \
    *p++ = GS_SET_TEX0(FILTER_WORK_BP, (width) / 64, 0, 9, (th), 1, 0, 0, 0, 0, 0, 0);             \
    *p++ = GS_TEX0_2;                                                                              \
    *p++ = GS_SET_PRIM(GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 1, 0);                                    \
    *p++ = GS_PRIM;                                                                                \
}

/* The image as count sprites texW wide, dy/16 pixels down; bottomV is the far corner's v. */
#define DRAW_STRIPS(bottomV, dy)                                                                   \
{                                                                                                  \
    int i;                                                                                         \
                                                                                                   \
    for (i = 0; i < count; i++) {                                                                  \
        *p++ = GS_SET_SCISSOR(i * texW, (i + 1) * texW - 1, 0, texH - 1);                          \
        *p++ = GS_SCISSOR_2;                                                                       \
        *p++ = GS_SET_UV((i * texW << 4) + 8, 8);                                                  \
        *p++ = GS_UV;                                                                              \
        *p++ = GS_SET_XYZ((GS_WINDOW_CENTER - texW / 2 + i * texW) << 4,                           \
                          ((GS_WINDOW_CENTER - texH / 2) << 4) + (dy), 0x100);                     \
        *p++ = GS_XYZF2;                                                                           \
        *p++ = GS_SET_UV(((i + 1) * texW << 4) + 8, (bottomV));                                    \
        *p++ = GS_UV;                                                                              \
        *p++ = GS_SET_XYZ((GS_WINDOW_CENTER - texW / 2 + (i + 1) * texW) << 4,                     \
                          ((GS_WINDOW_CENTER + texH / 2) << 4) + (dy), 0x100);                     \
        *p++ = GS_XYZF2;                                                                           \
    }                                                                                              \
}

/* One field as 32-pixel columns, dy/16 pixels down, around window y 0x870 (0x30C62C), with v
 * shifted by D_003C3CD8 times field. The locals top and bottom are our guess: written into the
 * GS_SET_XYZ, 41 words differ (of 1163). */
#define DRAW_COLUMNS(dy)                                                                           \
{                                                                                                  \
    for (x = 0; x < D_003C1180; x += 32) {                                                         \
        int top = 0x870 - D_003C118C / 2;                                                          \
        int bottom = 0x870 + D_003C118C / 2;                                                       \
        unsigned int ofs = D_003C3CD8 * field;                                                     \
                                                                                                   \
        *p++ = GS_SET_SCISSOR(x, x + 31, 0, D_003C118C - 1);                                       \
        *p++ = GS_SCISSOR_2;                                                                       \
        *p++ = GS_SET_UV(8, ofs + 0x10);                                                           \
        *p++ = GS_UV;                                                                              \
        *p++ = GS_SET_XYZ((GS_WINDOW_CENTER - D_003C1180 / 2) << 4, (top << 4) + (dy), 0x100);     \
        *p++ = GS_XYZF2;                                                                           \
        *p++ = GS_SET_UV((D_003C1180 << 4) | 8, ((D_003C118C + 1) << 3) + ofs + 8);                \
        *p++ = GS_UV;                                                                              \
        *p++ = GS_SET_XYZ((GS_WINDOW_CENTER + D_003C1180 / 2) << 4, (bottom << 4) + (dy), 0x100);  \
        *p++ = GS_XYZF2;                                                                           \
    }                                                                                              \
}

/* With argument 0, full height: the source image (D_003C1180 by D_003C118C, or D_003C11A4
 * by D_003C11A8 in PAL) is drawn as sprite strips, one opaque pass, then outside PAL two blended
 * passes D_003C3CD0 (1/16 pixel) higher and lower. While flags5D8 has GAMEFLAG_OPAQUE_ONLY it draws
 * the opaque pass only, in a fixed colour. With any other argument it draws one field at half
 * height in 32-pixel columns: an opaque pass and the two blended passes. */
__attribute__((section(".text.func_0030B870")))
void func_0030B870(int half)
{
    /* (unsigned long *): the packet, declared as bytes, is written in doublewords */
    unsigned long *p = (unsigned long *)D_00752D80;

    if (!half) {
        unsigned long *dmaTag;
        unsigned long *gifTag;
        int texH;
        int texW;
        int count;
        int qwc;

        D_003C1180 = 512;
        D_003C1184 = 512.0f;
        D_003C118C = 448;
        D_003C1190 = 448.0f;
        D_003C11C4 = 448;
        D_003C1198 = 512;
        D_003C119C = 512.0f;
        D_003C11A0 = 256.0f;
        D_00586B80 = 1824;
        D_00586B84 = 1824.0f;
        D_003C11B4 = 256;
        D_003C11B8 = 9;
        D_003C11BC = 8;
        D_00586B88 = 448.0f / 480.0f;
        D_003C11C8 = 0x400;
        D_003C11AC = 0x2800;

        SET_HALF_OFFSETS(D_007474A0.field & 1, 0);

        /* texW is the width of the image and of one strip; count, the image's width in strips,
         * is 1. Retail divides (0x30BA14, 0x30BA3C). */
        if (!GameWork_isPal()) {
            texW = D_003C1180;
            count = D_003C1180 / texW;
            texH = D_003C118C;
        } else {
            texW = D_003C11A4;
            count = D_003C11A4 / texW;
            texH = D_003C11A8;
        }
        D_003C1188 = texW;
        D_003C1194 = texH;

        if (!(GAMEWORK_AT(flags5D8) & GAMEFLAG_OPAQUE_ONLY)) {
            dmaTag = p++;
            *p++ = 0;
            gifTag = p++;
            *p++ = GS_AD;
            ADD_DRAW_REGS(texW, 9);
            if (!GameWork_isPal()) {
                /* (unsigned int), here and below: retail reads the int zero-extended
                 * (lwu 0x30BBB4, 0x30C590) */
                *p++ = GS_SET_RGBAQ((unsigned int)D_003C3CCC, (unsigned int)D_003C3CCC,
                                    (unsigned int)D_003C3CCC, 0x80, 0);
            } else {
                *p++ = GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0);
            }
            *p++ = GS_RGBAQ;
            *p++ = GS_SET_XYOFFSET((GS_WINDOW_CENTER - texW / 2) << 4,
                                   (GS_WINDOW_CENTER - texH / 2) << 4);
            *p++ = GS_XYOFFSET_2;
            DRAW_STRIPS((texH << 4) + 8, 0);

            if (!GameWork_isPal()) {
                /* Two more passes, blended, D_003C3CD0 higher and lower. Unlike the opaque
                 * pass they read the height from D_003C118C in the loop (0x30BE6C,
                 * 0x30BFC4). */
                unsigned int col;

                *p++ = GS_SET_PRIM(GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 1, 0); /* blended */
                *p++ = GS_PRIM;
                /* (unsigned int): a logical shift (srl 0x30BD90) */
                col = (unsigned int)(0x80 - D_003C3CCC) >> 1;
                *p++ = GS_SET_RGBAQ(col, col, col, 0x80, 0);
                *p++ = GS_RGBAQ;
                DRAW_STRIPS((D_003C118C << 4) + 8, -D_003C3CD0);
                DRAW_STRIPS((D_003C118C << 4) + 8, D_003C3CD0);
            }
        } else {
            dmaTag = p++;
            *p++ = 0;
            gifTag = p++;
            *p++ = GS_AD;
            ADD_DRAW_REGS(texW, 9);
            *p++ = GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0);
            *p++ = GS_RGBAQ;
            DRAW_STRIPS((texH << 4) + 8, 0);
        }

        *p++ = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
        *p++ = GS_TEST_2;
        /* (char *): the length in bytes; (unsigned int): a logical shift (srl 0x30C320) */
        qwc = (unsigned int)((char *)p - (char *)dmaTag) >> 4;
        *dmaTag = qwc | DMATAG_END;
        *gifTag = (qwc - 1) | GIFTAG_EOP | GIFTAG_NREG1;
    } else {
        /* One field: half the height. The packet has a fixed size, so its tag counts are constants:
         * 0xFC A+D entries (9 registers, three passes of 16 columns of 5, PRIM and RGBAQ for the
         * blend, TEST), and one quadword more for the GIF tag. */
        int field;
        int x;

        D_003C118C = 224;
        D_003C1190 = 224.0f;
        D_003C1198 = 256;
        D_003C119C = 256.0f;
        D_003C11A0 = 128.0f;
        D_00586B80 = 1936;
        D_00586B84 = 1936.0f;
        D_003C11B4 = 128;
        D_003C11B8 = 8;
        D_003C11BC = 7;
        D_00586B88 = 224.0f / 480.0f;
        D_003C11C8 = 0x200;
        D_003C11AC = 0x1500;

        SET_HALF_OFFSETS(D_007474A0.frame & 1, D_007474A0.field);

        *p++ = DMATAG_END | 0xFD;
        *p++ = 0;
        *p++ = GIFTAG_NREG1 | GIFTAG_EOP | 0xFC;
        *p++ = GS_AD;
        ADD_DRAW_REGS(D_003C1180, 8);
        *p++ = GS_SET_RGBAQ((unsigned int)D_003C3CCC, (unsigned int)D_003C3CCC,
                            (unsigned int)D_003C3CCC, 0x80, 0);
        *p++ = GS_RGBAQ;

        field = D_007474A0.field;
        DRAW_COLUMNS(0);

        *p++ = GS_SET_PRIM(GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 1, 0);
        *p++ = GS_PRIM;
        {
            unsigned int col = (unsigned int)(0x80 - D_003C3CCC) >> 1;

            *p++ = GS_SET_RGBAQ(col, col, col, 0x80, 0);
        }
        *p++ = GS_RGBAQ;
        DRAW_COLUMNS(-D_003C3CD0);
        DRAW_COLUMNS(D_003C3CD0);

        *p++ = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
        *p++ = GS_TEST_2;
    }
}

