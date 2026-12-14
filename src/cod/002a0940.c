/* sn-2.95.3-136 matched TU. */

#include "godhand/gsPacket.h"
#include "godhand/gameWork.h"

/* The draw context's filter words. Both are 64-bit flag sets. */
#define FILTER_PASSES(ctx)  (*(unsigned long *)((ctx) + 0x140C8))  /* which passes run */
#define FILTER_EXTRA(ctx)                                                                          \
    (*(unsigned long *)((ctx) + 0x14098)) /* extra passes, bit 1 also gates the first */
#define FILTER_FADE_A(ctx)  (*(char *)((ctx) + 0x19AD8))
#define FILTER_FADE_B(ctx)  (*(short *)((ctx) + 0x19ADA))

/* The filter's work buffer, in 64-word blocks; FRAME takes it in 2048-word pages. */
#define FILTER_WORK_FBP     0xE00

#define GS_XYOFFSET_2       0x19
#define GS_TEST_2           0x48
#define GS_ZBUF_2           0x4F
#define GS_REG_3B           0x3B

extern void cFILTER_gif_tag_start(char *ctx, int a1, long a2);
extern void cFILTER_gif_tag_end(char *ctx);
extern void GifPacket_closeAndQueue(char *ctx);
extern void func_00299DE0(char *ctx);
extern void cFILTER_drawOverlayStrips(char *ctx);
extern void func_0029AC10(char *ctx);
extern void func_0029BAB8(char *ctx);
extern void cFILTER_remapChannels(char *ctx);
extern void func_0029DA70(char *ctx);
extern void func_0029E8E0(char *ctx);
extern void func_002A39A8(char *ctx);
extern void func_0029E2C0(char *ctx);
extern void func_002A0C60(char *ctx);
extern void func_002A10E8(char *ctx);
extern void func_002A1640(char *ctx);
extern void func_002A1BF8(char *ctx);
extern int D_00747A24;                  /* GameWork.flags under its own symbol */

/* Bit 5 of GameWork.flags. Retail tests it as a 64-bit value (dsrl). */
static __inline__ unsigned long gameFlagBit5(void)
{
    unsigned long flags = D_00747A24;
    unsigned long bit = flags >> 5;

    return bit & 1;
}

/* Run every screen filter pass the context enables, then restore the frame
 * buffer, scissor, z buffer and test registers and queue the packet. Does
 * nothing while bit 26 of GameWork.flags5E0 is set. */
__attribute__((section(".text.classCFILTER_TAG_Filter_main")))
void classCFILTER_TAG_Filter_main(char *ctx)
{
    unsigned int fbp;
    unsigned int *sysFlags = &D_007474A0.flags5E0;
    GameWork *gw;
    unsigned long m;
    unsigned long lo;

    if (*sysFlags & 0x4000000) {
        return;
    }
    gw = &D_007474A0;
    /* The shifted term is always zero; only combine can prove it, so fbp stays
     * a variable in a saved register as retail keeps it. With the masked value
     * as a 32-bit temporary the set of fbp lands after the first call. */
    lo = (unsigned int)ctx & 0xFF;
    fbp = (lo >> 8) + FILTER_WORK_FBP;
    cFILTER_gif_tag_start(ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, GS_REG_3B, 0x8000L << 24);
    if (!(FILTER_PASSES(ctx) & 0x1000)) {
        if ((FILTER_PASSES(ctx) & 0x80) || (FILTER_EXTRA(ctx) & 2) ||
            (FILTER_PASSES(ctx) & 0x4018)) {
            func_00299DE0(ctx);
        }
    }
    if (FILTER_PASSES(ctx) & 0x100) cFILTER_drawOverlayStrips(ctx);
    if (FILTER_PASSES(ctx) & 0x2) func_0029AC10(ctx);
    if (FILTER_PASSES(ctx) & 0x20) func_0029BAB8(ctx);
    if ((FILTER_PASSES(ctx) & 0x1040) == 0x40) cFILTER_remapChannels(ctx);
    if ((FILTER_PASSES(ctx) & 0x1080) == 0x80) func_0029DA70(ctx);
    if ((FILTER_PASSES(ctx) & 0x1008) == 0x8) func_0029E8E0(ctx);
    if ((FILTER_PASSES(ctx) & 0x5000) == 0x4000) func_002A39A8(ctx);
    if ((FILTER_PASSES(ctx) & 0x1010) == 0x10) func_0029E2C0(ctx);
    {
        /* A long flag: a plain test of bit 0 adds a dsll32/dsra32 pair. */
        long on = FILTER_EXTRA(ctx) & 1;

        if (on != 0) func_002A0C60(ctx);
    }
    if (FILTER_EXTRA(ctx) & 2) func_002A10E8(ctx);
    if ((FILTER_EXTRA(ctx) & 4) || gameFlagBit5()) func_002A1640(ctx);
    m = FILTER_PASSES(ctx);
    if ((m & 0x400) || (D_00747A24 & 0x20000) || (m & 0x1000)) {
        func_002A1BF8(ctx);
    } else {
        FILTER_FADE_A(ctx) = 0;
        FILTER_FADE_B(ctx) = 0;
    }
    cFILTER_gif_tag_end(ctx);
    cFILTER_gif_tag_start(ctx, 1, 0xE);
    PushEntryAtField10000_299868(ctx, GS_TEXFLUSH, GS_TEXFLUSH_DATA);
    PushEntryAtField10000_299868(ctx, GS_XYOFFSET_2, *(long *)((char *)gw + 0x490));
    PushEntryAtField10000_299868(ctx, GS_ZBUF_2, 0xA0000F8);
    PushEntryAtField10000_299868(ctx, GS_TEST_2, 0x50000);
    PushEntryAtField10000_299868(ctx, GS_SCISSOR_2,
                                 GS_SET_SCISSOR(0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, GS_FRAME_2, GS_SET_FRAME(fbp >> 5, D_003C1180 / 64, 0, 0));
    cFILTER_gif_tag_end(ctx);
    GifPacket_closeAndQueue(ctx);
}
