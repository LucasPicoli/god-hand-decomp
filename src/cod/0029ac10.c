/* sn-2.95.3-136 matched TU. */

#include "godhand/gsPacket.h"

extern void cFILTER_gif_tag_start(int a0, int a1, long a2);
extern void cFILTER_gif_tag_end(int a0);
extern void func_00299A28(char *a0, int a1, int *pal);
extern void func_0029FAD8(char *ctx, int p1, int p2);
extern void func_0029FDE0(char *ctx, int p);
extern void func_0029FFB0(char *ctx, int p1, int p2, int xo, int yo);
extern void func_002A02D0(char *ctx, int p1, int p2, int xo, int yo, int fix);
extern void func_002A2ED0(char *a0, int *a1, int a2, unsigned int a3);
extern int D_003C11B8;
extern int D_005A0780[];

/* Which half of the double buffer the next strip reads; toggled after each pass. */
#define BUF(ctx) (*(unsigned int *)((ctx) + 0x10018))

/* Queues the screen filter's blur passes: it copies the screen at half size,
 * runs the blur kernel func_0029FAD8 to func_002A02D0 at growing offsets, and
 * blends the result back over the frame. */
__attribute__((section(".text.func_0029AC10")))
void func_0029AC10(char *ctx)
{
    unsigned int fbp;
    float q;
    int n0;
    int n1;
    int n2;
    int n3;
    unsigned int n;
    unsigned short s;

    q = 1.0f;
    BUF(ctx) = 0;
    PushEntryAtField10000_299868(ctx, 0x3F, 0xFF);
    PushEntryAtField10000_299868(ctx, 0x4D, GS_SET_FRAME(D_003C11AC >> 5, D_003C1180 / 128, 0, 0));
    PushEntryAtField10000_299868(ctx, 0x19,
        GS_SET_XYOFFSET((0x800 - D_003C1180 / 2) << 4, (0x800 - D_003C118C / 2) << 4));
    /* The work buffer sits at block 0xE00. The added term is always zero and
     * emits nothing: only combine can prove it, so CSE and GCSE treat fbp as a
     * variable, and gcc keeps it in a stack slot as retail does. This is
     * compiler steering. */
    fbp = (((unsigned int)ctx & 0xFF) >> 8) + 0xE00;
    PushEntryAtField10000_299868(ctx, 0x43, GS_SET_ALPHA(2, 2, 2, 0, 0));
    PushEntryAtField10000_299868(ctx, 0x4F, GS_SET_ZBUF(0xF8, 0xA, 1));
    PushEntryAtField10000_299868(ctx, 0x48, GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 1, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(fbp, D_003C1180 / 64, 0, 9, D_003C11B8, 1, 1, 0, 0, 1, 0, 2));
    PushEntryAtField10000_299868(ctx, 0x15, 0x60);
    {
        union { float f; unsigned int i; } u;
        u.f = q;
        PushEntryAtField10000_299868(ctx, 1, (unsigned long)u.i << 32);
    }
    PushEntryAtField10000_299868(ctx, 0, 0x316);
    for (n0 = 0; n0 < D_003C1180 / 64; n0++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n0 * 32, n0 * 32 + 0x1F, 0, D_003C11B4 - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(BUF(ctx) << 4, BUF(ctx) << 4));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 << 4) + BUF(ctx) * 18, (D_003C118C << 4) + BUF(ctx) * 18));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ(0x800 << 4, (D_00586B80 + D_003C118C / 2) << 4, 0xFFFF));
    }
    BUF(ctx) ^= 1;
    PushEntryAtField10000_299868(ctx, 0, 0x316);
    PushEntryAtField10000_299868(ctx, 0x4D,
        GS_SET_FRAME((D_003C11AC + D_003C11C8) >> 5, D_003C1180 / 128, 2, 0x3FFF));
    PushEntryAtField10000_299868(ctx, 0x19,
        GS_SET_XYOFFSET((0x800 - D_003C1180 / 2) << 4, (0x800 - D_003C118C / 2) << 4));
    PushEntryAtField10000_299868(ctx, 0x41, GS_SET_SCISSOR(0, 0x1FF, 0, 0x1FE));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C * 2));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC, D_003C1180 / 128, 2, 8, D_003C11BC + 1, 1, 1, 0, 0, 0, 0, 0));
    PushEntryAtField10000_299868(ctx, 0x15, 0);
    for (n1 = 0; n1 < D_003C1180 / 128; n1++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n1 * 64, n1 * 64 + 0x3F, 0, D_003C11B4 * 2 - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(8, 8));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x808 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 / 2 << 4) + 9, (D_003C11B4 * 2 << 4) + 9));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ(0x808 << 4, (D_00586B80 + D_003C11B4 + D_003C11B4) << 4, 0xFFFF));
    }
    func_002A2ED0(ctx + 0x140DC, D_005A0780, 0, 0x80808080);
    cFILTER_gif_tag_end((int)ctx);
    func_00299A28(ctx, 0x1C04, D_005A0780);
    cFILTER_gif_tag_start((int)ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, 0, 0x356);
    PushEntryAtField10000_299868(ctx, 0x4D, GS_SET_FRAME(D_003C11AC >> 5, D_003C1180 / 128, 0, 0));
    PushEntryAtField10000_299868(ctx, 0x41,
        GS_SET_SCISSOR(0, D_003C1180 / 2 - 1, 0, D_003C11B4 - 1));
    PushEntryAtField10000_299868(ctx, 0x43, GS_SET_ALPHA(1, 2, 0, 2, 0));
    PushEntryAtField10000_299868(ctx, 9,
        GS_SET_CLAMP(2, 2, 0, D_003C1180 / 2 - 1, 0, D_003C118C / 2 - 1));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC + D_003C11C8, D_003C1180 / 128, 0x1B, 8, D_003C11BC,
                    1, 1, 0x1C04, 0, 0, 0, 1));
    PushEntryAtField10000_299868(ctx, 0x15, 0x60);
    for (n2 = 0; n2 < D_003C1180 / 64; n2++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n2 * 32, n2 * 32 + 0x1F, 0, D_003C11B4 - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(BUF(ctx) << 4, BUF(ctx) << 4));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 / 2 << 4) + BUF(ctx) * 18, (D_003C118C / 2 << 4) + BUF(ctx) * 18));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ(0x800 << 4, (D_00586B80 + D_003C118C / 2) << 4, 0xFFFF));
    }
    BUF(ctx) ^= 1;
    PushEntryAtField10000_299868(ctx, 9,
        GS_SET_CLAMP(2, 2, 1, D_003C1180 / 2 - 1, 1, D_003C118C / 2 - 1));
    s = *(unsigned short *)(ctx + 0x1433A);
    func_0029FAD8(ctx, 0, 2);
    func_0029FDE0(ctx, 1);
    func_0029FFB0(ctx, 2, 1, s, s);
    BUF(ctx) ^= 1;
    func_002A02D0(ctx, 2, 1, -s, s, 0x40);
    BUF(ctx) ^= 1;
    func_002A02D0(ctx, 2, 1, -s, -s, 0x30);
    BUF(ctx) ^= 1;
    func_002A02D0(ctx, 2, 1, s, -s, 0x20);
    n = *(unsigned char *)(ctx + 0x14335);
    while (n-- != 0) {
        s <<= 1;
        func_0029FAD8(ctx, 1, 2);
        func_0029FDE0(ctx, 1);
        func_0029FFB0(ctx, 2, 1, s, s);
        BUF(ctx) ^= 1;
        func_002A02D0(ctx, 2, 1, -s, s, 0x40);
        BUF(ctx) ^= 1;
        func_002A02D0(ctx, 2, 1, -s, -s, 0x30);
        BUF(ctx) ^= 1;
        func_002A02D0(ctx, 2, 1, s, -s, 0x20);
    }
    PushEntryAtField10000_299868(ctx, 0, 0x356);
    PushEntryAtField10000_299868(ctx, 0x3F, 0xFF);
    PushEntryAtField10000_299868(ctx, 0x4D,
        GS_SET_FRAME(fbp >> 5, D_003C1180 / 64, 0, 0xFF000000));
    PushEntryAtField10000_299868(ctx, 0x41,
        GS_SET_SCISSOR(0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, 0x43, GS_SET_ALPHA(0, 2, 2, 1, 0x80));
    PushEntryAtField10000_299868(ctx, 9, GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, 7,
        GS_SET_TEX0(D_003C11AC + D_003C11C8, D_003C1180 / 128, 0, 8, D_003C11BC,
                    0, 1, 0, 0, 1, 0, 2));
    PushEntryAtField10000_299868(ctx, 0x15, 0x60);
    for (n3 = 0; n3 < D_003C1180 / 32; n3++) {
        PushEntryAtField10000_299868(ctx, 0x41,
            GS_SET_SCISSOR(n3 * 32, n3 * 32 + 0x1F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, 3, GS_SET_UV(BUF(ctx) << 4, BUF(ctx) << 4));
        PushEntryAtField10000_299868(ctx, 0xD,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, 3,
            GS_SET_UV((D_003C1180 / 2 << 4) + BUF(ctx) * 18,
                      ((D_003C118C / 2 - 1) << 4) + BUF(ctx) * 18));
        PushEntryAtField10000_299868(ctx, 5,
            GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0xFFFF));
    }
    BUF(ctx) ^= 1;
}
