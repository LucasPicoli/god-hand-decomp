/* include/godhand/fpu.h - single FPU instructions that have to stay where retail has them, and
 * fpu_truncNonNeg, built from two of them. */
#ifndef GODHAND_FPU_H
#define GODHAND_FPU_H

/* sqrt.s dst, src as written. With __builtin_sqrtf, cc1 schedules the constant
 * loads ahead of the root; retail loads the operand, pads two nops and takes the
 * root first (0x26A874 in func_0026A838), and only a volatile sqrt.s keeps that
 * order. Use it per function, only where __builtin_sqrtf doesn't match. */
#define FPU_SQRT_S(dst, src) __asm__ volatile("sqrt.s %0, %1" : "=f"(dst) : "f"(src))

/* cvt.w.s dst, src, with the int bits left in an FPU register. Retail converts in place and
 * then moves the bits out (cvt.w.s $f0, $f0 at 0x2953BC in cEmSetParam_updateSetDataPos);
 * (int)f converts into a second register. Move the bits out with FPU_MFC1. */
#define FPU_CVT_W_S(dst, src) __asm__ volatile("cvt.w.s %0, %1" : "=f"(dst) : "f"(src))

/* mfc1 dst, src: the raw bits of an FPU register into an integer register (0x2953C0 in
 * cEmSetParam_updateSetDataPos). */
#define FPU_MFC1(dst, src) __asm__ volatile("mfc1 %0, %1" : "=r"(dst) : "f"(src))

/* f truncated to an integer, 0 when f is negative. Retail converts in place, then moves the bits
 * out (cvt.w.s $f1, $f1 at 0x2D8094 in func_002D8070, then mfc1). Each caller's comment gives
 * its figure with another form at the call. */
static __inline__ unsigned int fpu_truncNonNeg(float f)
{
    unsigned int r;

    if (f < 0.0f) {
        return 0;
    }
    FPU_CVT_W_S(f, f);
    FPU_MFC1(r, f);
    return r;
}

#endif
