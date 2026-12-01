/* sn-2.95.3-136 matched TU. */

#include "godhand/gsPacket.h"

extern void cFILTER_gif_tag_start(int a0, int a1, long a2);
extern void cFILTER_gif_tag_end(int a0);
extern void func_00299A28(char *a0, int a1, int *pal);
extern void printf_2E0D60(int a, int b, int c, int d, int e, int f, char *format, ...);
extern int D_003C1188;
extern int D_003C1194;
extern int D_003C11B8;
extern char D_0044AC88[];
extern unsigned char D_004A5F00[];
extern unsigned char D_004A6000[];
extern int D_004A6100[];
extern int D_004A6500[];

/* Queues the screen filter's GS register writes. Each pass draws the screen
 * as sprite strips 64 pixels wide. Two passes go through colour tables that
 * are built here and handed to func_00299A28. */
__attribute__((section(".text.func_00299DE0")))
void func_00299DE0(char *ctx)
{
    unsigned int fbp;
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int j;
    int n0;
    int n1;
    int n2;
    int n3;
    int n4;
    int d;
    int k;
    unsigned int f;

    /* The display buffer starts at block 0. The two tests below are never
     * true and emit nothing. They are compiler steering: they keep this store
     * in a block of its own until the second CSE pass, and that makes gcc
     * hold the zero in a stack slot for the last FRAME write, as retail does. */
    fbp = 0;
    if (fbp == 1 && ctx) {
        cFILTER_gif_tag_end((int)ctx);
    } else if (fbp && ctx) {
        cFILTER_gif_tag_end((int)ctx);
    }
    PushEntryAtField10000_299868(ctx, 0x3F, 0xFF);
    PushEntryAtField10000_299868(ctx, 0x46, 1);
    PushEntryAtField10000_299868(ctx, 0x19,
        GS_SET_XYOFFSET((0x800 - D_003C1180 / 2) << 4, (0x800 - D_003C118C / 2) << 4));
    PushEntryAtField10000_299868(ctx, 0x4D, GS_SET_FRAME(D_003C11AC >> 5, D_003C1180 / 64, 0, 0));
    PushEntryAtField10000_299868(ctx, 0x3B, GS_SET_TEXA(0, 0, 0x80));
    PushEntryAtField10000_299868(ctx, 0x43, GS_SET_ALPHA(2, 2, 2, 0, 0));
    PushEntryAtField10000_299868(ctx, 0x4F, GS_SET_ZBUF(0xF8, 0xA, 1));
    PushEntryAtField10000_299868(ctx, 0x48, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(0x1F00, D_003C1180 / 64, 0x3A, 9, D_003C11B8, 1, 1, 0, 0, 0, 0, 0));
    PushEntryAtField10000_299868(ctx, 0x15, 0);
    PushEntryAtField10000_299868(ctx, 0, 0x316);
    for (n0 = 0; n0 < D_003C1180 / 64; n0++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n0 * 64, n0 * 64 + 0x3F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(8, 8));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 << 4) + 9, (D_003C118C << 4) + 9));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0xFFFF));
    }
    PushEntryAtField10000_299868(ctx, 0x4D,
        GS_SET_FRAME(D_003C11AC >> 5, D_003C1180 / 64, 2, 0x3FFF));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C * 2));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC, D_003C1180 / 64, 2, 9, D_003C11B8 + 1, 1, 1, 0, 0, 0, 0, 0));
    for (n1 = 0; n1 < D_003C1180 / 64; n1++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n1 * 64, n1 * 64 + 0x3F, 0, D_003C118C * 2));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(8, 8));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x808 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 << 4) + 9, (D_003C118C * 2 << 4) + 9));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ((D_003C1180 - D_003C1180 / 2 + 0x808) << 4,
                       (D_00586B80 + D_003C118C + D_003C118C) << 4, 0xFFFF));
    }
    a = 0;
    j = 0;
    for (; a < 0x100; a++) {
        D_004A5F00[j] = a;
        D_004A6000[a] = j;
        if (a & 7) {
            j++;
        }
    }
    for (b = 0; b < 0x100; b++) {
        D_004A6100[b] = D_004A5F00[(~b >> 3) & 0x1F] << 24;
    }
    for (d = 0; d < 0x100; d++) {
        printf_2E0D60(8, 8, (d / 32) * 0x70 + 0x20, (d % 32 + 5) * 8, 2, 0x80FFFFFF,
                      D_0044AC88, d, D_004A6100);
    }
    cFILTER_gif_tag_end((int)ctx);
    func_00299A28(ctx, 0x1C04, D_004A6100);
    cFILTER_gif_tag_start((int)ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, 0x4F, GS_SET_ZBUF(0xF8, 0xA, 1));
    PushEntryAtField10000_299868(ctx, 0x4D,
        GS_SET_FRAME(D_003C11AC >> 5, D_003C1180 / 64, 0, 0xFFFFFF));
    PushEntryAtField10000_299868(ctx, 0x48, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC, D_003C1180 / 64, 0x1B, 9, D_003C11B8, 1, 1, 0x1C04, 0, 0, 0, 1));
    for (n2 = 0; n2 < D_003C1180 / 64; n2++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n2 * 64, n2 * 64 + 0x3F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(8, 8));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0x1BFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 << 4) + 9, (D_003C118C << 4) + 9));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0x1BFF));
    }
    for (c = 0; c < 0x100; c++) {
        D_004A6500[c] = D_004A5F00[(unsigned char)(D_004A6000[c] + 0x20)] << 24;
    }
    cFILTER_gif_tag_end((int)ctx);
    func_00299A28(ctx, 0x1C04, D_004A6500);
    cFILTER_gif_tag_start((int)ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC, D_003C1180 / 64, 0x1B, 9, D_003C11B8, 1, 1, 0x1C04, 0, 0, 0, 1));
    for (k = 1; k < 7; k++) {
        for (n3 = 0; n3 < D_003C1180 / 64; n3++) {
            PushEntryAtField10000_299868(ctx, 0x41,
                GS_SET_SCISSOR(n3 * 64, n3 * 64 + 0x3F, 0, D_003C118C - 1));
            PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(8, 8));
            PushEntryAtField10000_299868(ctx, 0xD,
                GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, (k << 10) - 1));
            PushEntryAtField10000_299868(ctx, 3,
                GS_SET_UV((D_003C1180 << 4) + 9, (D_003C118C << 4) + 9));
            PushEntryAtField10000_299868(ctx, 5,
                GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                           (D_00586B80 + D_003C118C) << 4, (k << 10) - 1));
        }
    }
    PushEntryAtField10000_299868(ctx, 0x4D, GS_SET_FRAME(fbp >> 5, D_003C1188 / 64, 0, 0xFFFFFF));
    PushEntryAtField10000_299868(ctx, 0x48, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC, D_003C1180 / 64, 0, 9, D_003C11B8, 1, 1, 0, 0, 0, 0, 1));
    PushEntryAtField10000_299868(ctx, 0x19,
        GS_SET_XYOFFSET((0x800 - D_003C1188 / 2) << 4, (0x800 - D_003C1194 / 2) << 4));
    for (n4 = 0; n4 < D_003C1188 / 64; n4++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n4 * 64, n4 * 64 + 0x3F, 0, D_003C1194 - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(8, 8));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x800 - D_003C1188 / 2) << 4, (0x800 - D_003C1194 / 2) << 4, 0x1BFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 << 4) + 9, (D_003C118C << 4) + 9));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ((0x800 + D_003C1188 / 2) << 4, (0x800 + D_003C1194 / 2) << 4, 0x1BFF));
    }
    PushEntryAtField10000_299868(ctx, 0x19,
        GS_SET_XYOFFSET((0x800 - D_003C1180 / 2) << 4, (0x800 - D_003C118C / 2) << 4));
}
