/* include/godhand/fpu.h - single FPU instructions that have to stay where retail has them, and
 * fpu_truncNonNeg, built from two of them. FPU_TRUNC and FPU_FRAC are two and three
 * instructions, for the register retail fixes in them. */
#ifndef GODHAND_FPU_H
#define GODHAND_FPU_H

/* sqrt.s dst, src as written. With __builtin_sqrtf, cc1 schedules the constant
 * loads ahead of the root; retail loads the operand, pads two nops and takes the
 * root first (0x26A874 in func_0026A838), and only a volatile sqrt.s keeps that
 * order. Use it per function, only where __builtin_sqrtf doesn't match. */
#define FPU_SQRT_S(dst, src) __asm__ volatile("sqrt.s %0, %1" : "=f"(dst) : "f"(src))

/* abs.s x, x: the absolute value in x's own register (0x106534 in penClothAtMake).
 * __builtin_fabsf puts the result in a second register. */
#define FPU_ABS_S(x) __asm__ volatile("abs.s %0, %0" : "+f"(x))

/* abs.s dst, src: the absolute value in another register, taken where it is written (0x136158 in
 * func_00136030). There FPU_ABS_S and __builtin_fabsf both give other code. */
#define FPU_ABS_S_TO(dst, src) __asm__ volatile("abs.s %0, %1" : "=f"(dst) : "f"(src))

/* |x| through FPU_ABS_S, for a value the caller still needs. */
static __inline__ float fpu_absInPlace(float x)
{
    FPU_ABS_S(x);
    return x;
}

/* dst = a / b: a nop, then div.s. For a unit whose fp_hazard_rules put two nops before every other
 * divide (0x106CD0 and 0x1071E4 in penClothAtCkBorder have one). The nop is in the asm because a
 * rule pads every divide in the unit alike, and noreorder keeps the rules from adding theirs. */
#define FPU_NOP_DIV_S(dst, a, b)                                \
    __asm__ volatile(".set push\n.set noreorder\nnop\ndiv.s %0, %1, %2\n.set pop" \
                     : "=f"(dst) : "f"(a), "f"(b))

/* cvt.w.s dst, src, with the int bits left in an FPU register. Retail converts in place and
 * then moves the bits out (cvt.w.s $f0, $f0 at 0x2953BC in cEmSetParam_updateSetDataPos);
 * (int)f converts into a second register. Move the bits out with FPU_MFC1. */
#define FPU_CVT_W_S(dst, src) __asm__ volatile("cvt.w.s %0, %1" : "=f"(dst) : "f"(src))

/* dst = src with its fraction cut off, converted there and back in the FPU with $f0 holding the
 * int bits. Retail has cvt.w.s $f0, src then cvt.s.w dst, $f0 with dst the register src was in
 * (0x14927C and 0x149280 in func_00149220); (float)(int) moves the bits through a GPR. $f0 in the
 * text is retail's fixed register, as $f4 is in FPU_FROM_INT_F4. "memory": retail reads the field
 * again after the conversion (0x149284). */
#define FPU_TRUNC(dst, src) \
    __asm__ volatile("cvt.w.s $f0, %1\n\tcvt.s.w %0, $f0" : "=f"(dst) : "f"(src) : "$f0", "memory")

/* dst = src less its FPU_TRUNC, the truncated value left in $f0 (0x1574AC to 0x1574B4 in
 * RoundFloat). The sub.s is in the asm because FPU_TRUNC cannot return in $f0, the register it
 * clobbers: with FPU_TRUNC and a C subtraction, 2 words of RoundFloat differ (of 21). */
#define FPU_FRAC(dst, src)                                                               \
    __asm__ volatile("cvt.w.s $f0, %1\n\tcvt.s.w $f0, $f0\n\tsub.s %0, %1, $f0" : "=f"(dst) \
                     : "f"(src) : "$f0")

/* dst (int) = f, converted in its own register and then moved out, as one step: retail's pairs
 * cvt.w.s $f0, $f0; mfc1 in func_001FB1C0 (0x1FB228, 0x1FB22C and three more). f is changed. */
#define FPU_TO_INT(dst, f) \
    __asm__ volatile("cvt.w.s %1, %1\n\tmfc1 %0, %1" : "=r"(dst), "+f"(f))

/* cvt.s.w dst, src, with the int bits already in an FPU register: the other direction of
 * FPU_CVT_W_S. Being volatile, it also keeps cc1 from moving a later constant load above it
 * (0x1FB47C in cCoreSave_spawnItems). */
#define FPU_CVT_S_W(dst, src) __asm__ volatile("cvt.s.w %0, %1" : "=f"(dst) : "f"(src))

/* dst = (float)n through $f4: mtc1 then cvt.s.w, one conversion as FPU_TO_INT is.
 * Used only by Rand_nextFloat (0x30F52C, 0x30F530). Of retail's 1,149 mtc1 and
 * cvt.s.w pairs, 1,148 write the result back to the same register; this one goes
 * from $f4 to $f1. With an "=&f" scratch instead, cc1 picks $f1: 2 words differ
 * (of 13). $f4 in the text is a measured pin, as $8 is in VU0_LOAD_SCALAR. */
#define FPU_FROM_INT_F4(dst, n)                    \
    __asm__ volatile("mtc1 %1, $f4\n\t"            \
                     "cvt.s.w %0, $f4" : "=f"(dst) : "r"(n) : "$f4")

/* dst = (float)n, moved and converted in dst's own register as one step (0x295540 to 0x295548 in
 * cEmSetParam_getSetDataPos). There the three results are in $f3, $f2 and $f0; with a separate
 * mtc1 and FPU_CVT_S_W they are not, and 10 words differ (of 47). "memory": after a
 * conversion func_002F5788 loads its record pointer again (0x2F58E8), though nothing between the
 * two loads (0x2F587C) can change it, so retail's step is one the compiler takes to write memory;
 * without it 2 words differ there. */
#define FPU_FROM_INT(dst, n) \
    __asm__ volatile("mtc1 %1, %0\n\tcvt.s.w %0, %0" : "=f"(dst) : "r"(n) : "memory")

/* mfc1 dst, src: the raw bits of an FPU register into an integer register (0x2953C0 in
 * cEmSetParam_updateSetDataPos). */
#define FPU_MFC1(dst, src) __asm__ volatile("mfc1 %0, %1" : "=r"(dst) : "f"(src))

/* n + 1 unless a == b: the last step of rounding up, as retail has it (0x159B1C to 0x159B2C in
 * func_00159AD0): c.eq.s, nop, then bc1tl over the addiu with a nop in its slot. No other bc1tl or
 * bc1fl in the game has a nop slot, so we take it for hand-written assembly. */
#define FPU_INC_IF_NE_S(n, a, b)                                                      \
    __asm__ volatile(".set push\n.set noreorder\nc.eq.s %1, %2\nnop\nbc1tl 1f\nnop\n" \
                     "addiu %0, %0, 1\n1:\n.set pop" : "+r"(n) : "f"(a), "f"(b))

/* f with its fraction cut off, as a value (FPU_TRUNC). The helper is our guess. */
static __inline__ float fpu_trunc(float f)
{
    float r;

    FPU_TRUNC(r, f);
    return r;
}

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

/* fpu_truncNonNeg of *f. Our guess, standing in for a helper that takes its argument by reference:
 * with fpu_truncNonNeg(v.w * 10.0f) func_0031A6B0 has 6 words other than retail's (of 26), in
 * the registers from 0x31A6D4 to 0x31A6FC. */
static __inline__ unsigned int fpu_truncNonNegAt(const float *f)
{
    return fpu_truncNonNeg(*f);
}

#endif
