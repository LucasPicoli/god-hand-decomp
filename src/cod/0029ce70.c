/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, as sn (sibling func_0029AC10). */

#include "godhand/gsPacket.h"

extern void cFILTER_gif_tag_start(int a0, int a1, long a2);
extern void cFILTER_gif_tag_end(int a0);
extern void func_00299BA0(char *a0, int a1, int *pal, int mode);
extern void func_002A2ED0(char *a0, int *a1, int a2, unsigned int a3);
extern int D_003C11B8;
extern int D_005A0780[];

/* Which half of the double buffer the next strip reads; toggled after each pass. */
#define BUF(ctx) (*(unsigned int *)((ctx) + 0x10018))

/* Queues the screen filter's three palette passes: it copies the frame into
 * the work buffer at block 0xE00, then draws the frame back through the
 * palette three times (modes 0, 1 and 2), each pass writing one colour
 * channel through the frame mask. */
__attribute__((section(".text.cFILTER_remapChannels")))
void cFILTER_remapChannels(char *ctx)
{
    unsigned int fbp;
    int n0;
    int n1;
    int n2;
    int n3;

    /* Always zero; keeps fbp a variable as in func_0029AC10. */
    fbp = (((unsigned int)ctx & 0xFF) >> 8) + 0xE00;
    BUF(ctx) = 0;
    PushEntryAtField10000_299868(ctx, 0x3F, 0xFF);
    PushEntryAtField10000_299868(ctx, 0, 0x316);
    PushEntryAtField10000_299868(ctx, 0x4D,
                                 GS_SET_FRAME(D_003C11AC >> 5, D_003C1180 / 64, 2, 0x3FFF));
    PushEntryAtField10000_299868(ctx, 0x19,
        GS_SET_XYOFFSET((0x800 - D_003C1180 / 2) << 4, (0x800 - D_003C118C / 2) << 4));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C * 2));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(fbp, D_003C1180 / 64, 2, 9, D_003C11B8 + 1, 1, 1, 0, 0, 1, 0, 2));
    PushEntryAtField10000_299868(ctx, 0x4F, GS_SET_ZBUF(0xF8, 0x3A, 1));
    for (n0 = 0; n0 < D_003C1180 / 64; n0++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n0 * 64, n0 * 64 + 0x3F, 0, D_003C118C * 2 - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(8, 8));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x808 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 << 4) + 9, (D_003C118C << 5) + 9));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ((D_003C1180 - D_003C1180 / 2 + 0x808) << 4,
                       (D_00586B80 + D_003C118C + D_003C118C) << 4, 0xFFFF));
    }
    BUF(ctx) ^= 1;
    func_002A2ED0(ctx + 0x141A4, D_005A0780, 0, 0x80808080);

    cFILTER_gif_tag_end((int)ctx);
    func_00299BA0(ctx, 0x1C04, D_005A0780, 0);
    cFILTER_gif_tag_start((int)ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, 0, 0x356);
    PushEntryAtField10000_299868(ctx, 0x4D, GS_SET_FRAME(fbp >> 5, D_003C1180 / 64, 0, 0xFFFFFF00));
    PushEntryAtField10000_299868(ctx, 0x41, GS_SET_SCISSOR(0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, 0x43, GS_SET_ALPHA(1, 2, 0, 2, 0));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC, D_003C1180 / 64, 0x1B, 9, D_003C11B8, 1, 1, 0x1C04, 0, 0, 0, 1));
    PushEntryAtField10000_299868(ctx, 0x15, 0x60);
    for (n1 = 0; n1 < D_003C1180 / 64; n1++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n1 * 64, n1 * 64 + 0x3F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(BUF(ctx) << 4, BUF(ctx) << 4));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 << 4) + BUF(ctx) * 18, (D_003C118C << 4) + BUF(ctx) * 18));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0xFFFF));
    }

    cFILTER_gif_tag_end((int)ctx);
    func_00299BA0(ctx, 0x1C04, D_005A0780, 1);
    cFILTER_gif_tag_start((int)ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, 0, 0x356);
    PushEntryAtField10000_299868(ctx, 0x4D, GS_SET_FRAME(fbp >> 5, D_003C1180 / 64, 0, 0xFFFF00FF));
    PushEntryAtField10000_299868(ctx, 0x41, GS_SET_SCISSOR(0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, 0x43, GS_SET_ALPHA(1, 2, 0, 2, 0));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC, D_003C1180 / 64, 0x1B, 9, D_003C11B8, 1, 1, 0x1C04, 0, 0, 0, 1));
    PushEntryAtField10000_299868(ctx, 0x15, 0x60);
    for (n2 = 0; n2 < D_003C1180 / 64; n2++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n2 * 64, n2 * 64 + 0x3F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(BUF(ctx) << 4, BUF(ctx) << 4));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 << 4) + BUF(ctx) * 18, (D_003C118C << 4) + BUF(ctx) * 18));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0xFFFF));
    }

    cFILTER_gif_tag_end((int)ctx);
    func_00299BA0(ctx, 0x1C04, D_005A0780, 2);
    cFILTER_gif_tag_start((int)ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, 0, 0x356);
    PushEntryAtField10000_299868(ctx, 0x4D, GS_SET_FRAME(fbp >> 5, D_003C1180 / 64, 0, 0xFF00FFFF));
    PushEntryAtField10000_299868(ctx, 0x41, GS_SET_SCISSOR(0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, 0x43, GS_SET_ALPHA(1, 2, 0, 2, 0));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC, D_003C1180 / 64, 0x1B, 9, D_003C11B8, 1, 1, 0x1C04, 0, 0, 0, 1));
    PushEntryAtField10000_299868(ctx, 0x15, 0x60);
    for (n3 = 0; n3 < D_003C1180 / 64; n3++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n3 * 64, n3 * 64 + 0x3F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(BUF(ctx) << 4, BUF(ctx) << 4));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 << 4) + BUF(ctx) * 18, (D_003C118C << 4) + BUF(ctx) * 18));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0xFFFF));
    }
    BUF(ctx) ^= 1;
}
