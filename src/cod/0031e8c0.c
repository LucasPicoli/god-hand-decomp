/* ee-2.9-991111 matched TU. */

#include "godhand/ehFrameObj.h"
#include "godhand/globals.h"
#include "godhand/libgraph.h"
#include "godhand/sceMpeg.h"
#include "godhand/sif.h"

extern long long *get_reg_addr(int col, void *a1, int a2);
extern int SignalSema(int);
extern int D_003F9810;
extern int D_003F8668;
extern void *GetD003F8560_395388(void);
extern void func_003B06D8(int a);
extern int RemoveIntcHandler(int a, int b);
extern int AddIntcHandler(int a, void *b, int c);
extern void func_003B0740(int a);
extern double __pack_d(void *);

__attribute__((section(".text.next_stack_level")))
FrameState *next_stack_level(void *a0, FrameState *a1, FrameState *a2)
{
    FrameState *s0;
    FrameState *s1;
    unsigned short col;

    s1 = a1;
    s0 = __frame_state_for(a0, a2);
    if (!s0) return 0;

    col = s0->cfa_reg;
    if (s1->saved[col]) {
        long long *p;
        long long val;
        p = get_reg_addr(col, s1, 0);
        val = *p;
        s0->cfa = (void *)(int)val;     /* casts: the register's low word is an address */
    } else {
        s0->cfa = s1->cfa;
    }
    s0->cfa = (char *)s0->cfa + s0->cfa_offset;     /* cast: the offset is in bytes */
    return s0;
}

__attribute__((section(".text._sceMpegOutputFrame")))
void _sceMpegOutputFrame(MpegDec *dec, int frameNum, int seqFrameNum)
{
    if (seqFrameNum != 0) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            _dispRefImage(dec,
                          dec->picture_coding_type == MPEG_B_TYPE ? dec->auxFrame : dec->fwdFrame,
                          frameNum - 1);
        } else {
            MpegPic *top;
            MpegPic *bot;

            if (dec->picture_coding_type == MPEG_B_TYPE) {
                top = dec->auxTop;
                bot = dec->auxBot;
            } else {
                top = dec->fwdTop;
                bot = dec->fwdBot;
            }
            _dispRefImageField(dec, top, bot, frameNum - 1);
        }
    }
    if (dec->newPtsState == 1) {
        dec->newPtsState = 2;
    }
}

__attribute__((section(".text.sceCdNcmdDiskReady")))
int sceCdNcmdDiskReady(void) {
    int s0;
    int v0;

    v0 = _sceCd_ncmd_prechk(2);
    if (v0 == 0) {
        return 0;
    }

    s0 = (int)&D_003F86C0;

    v0 = sceSifCallRpc((int)&D_003F9810, 0xE, 0, 0, 0, s0, 4, 0, 0);

    if (v0 < 0) {
        SignalSema(D_003F8668);
        return 0;
    }

    s0 = *(int *)UNCACHED(s0);  /* cast: the result word the IOP wrote */
    SignalSema(D_003F8668);
    return s0;
}

/* Set the vertical-sync callback (0: none); returns the one before it. */
__attribute__((section(".text.sceGsSyncVCallback")))
int (*sceGsSyncVCallback(int (*handler)(int)))(int) {
    sceGsGParam *gp = GetD003F8560_395388();
    int (*old)(int) = gp->sceGsVSCfunc;

    if (handler == 0) {
        func_003B06D8(2);
        RemoveIntcHandler(2, gp->sceGsVSCid);
        gp->sceGsVSCid = 0;
        gp->sceGsVSCfunc = 0;
    } else {
        if (old != 0) {
            func_003B06D8(2);
            RemoveIntcHandler(2, gp->sceGsVSCid);
        }
        gp->sceGsVSCfunc = handler;
        gp->sceGsVSCid = AddIntcHandler(2, handler, -1);
        func_003B0740(2);
    }
    return old;
}

typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } fp_class_type;
typedef long long DItype;
typedef unsigned long long UDItype;
typedef int SItype;
typedef struct {
  fp_class_type class;
  unsigned int sign;
  int normal_exp;
  union { UDItype ll; SItype l[2]; } fraction;
} fp_number_type;

__attribute__((section(".text.litodp")))
double litodp(SItype arg_a)
{
  fp_number_type in;

  in.class = CLASS_NUMBER;
  in.sign = arg_a < 0;
  if (!arg_a)
    {
      in.class = CLASS_ZERO;
    }
  else
    {
      in.normal_exp = 52 + 8;
      if (in.sign)
        {
          if (arg_a == (SItype) 0x80000000)
            {
              return -2147483648.0;
            }
          in.fraction.ll = (-arg_a);
        }
      else
        in.fraction.ll = arg_a;

      while (in.fraction.ll < (1ULL << (52 + 8)))
        {
          in.fraction.ll <<= 1;
          in.normal_exp -= 1;
        }
    }
  return __pack_d(&in);
}
