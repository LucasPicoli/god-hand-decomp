/* ee-2.9-991111 matched TU. */

#include "godhand/ehFrameObj.h"
#include "godhand/globals.h"
#include "godhand/libgraph.h"
#include "godhand/sceMpeg.h"
#include "godhand/sif.h"
#include "godhand/eeKernel.h"

extern sceSifClientData D_003F9810;
extern int D_003F8668;
extern void *GetD003F8560_395388(void);
extern void func_003B06D8(int a);
extern int RemoveIntcHandler(int a, int b);
extern int AddIntcHandler(int a, void *b, int c);
extern void func_003B0740(int a);
extern double __pack_d(void *);

/* next_stack_level is from gcc 2.95's libgcc2.c, under this notice: */
/* Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

__attribute__((section(".text.next_stack_level")))
FrameState *next_stack_level(void *pc, FrameState *udata, FrameState *caller_udata)
{
    caller_udata = __frame_state_for(pc, caller_udata);
    if (!caller_udata)
        return 0;

    if (udata->saved[caller_udata->cfa_reg])
        caller_udata->cfa = get_reg(caller_udata->cfa_reg, udata, 0);
    else
        caller_udata->cfa = udata->cfa;
    caller_udata->cfa += caller_udata->cfa_offset;

    return caller_udata;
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
    int *res;
    int r;

    r = _sceCd_ncmd_prechk(2);
    if (r == 0) {
        return 0;
    }

    res = &D_003F86C0;

    r = sceSifCallRpc(&D_003F9810, 0xE, 0, 0, 0, res, 4, 0, 0);

    if (r < 0) {
        SignalSema(D_003F8668);
        return 0;
    }

    r = *(int *)UNCACHED(res);  /* cast: the result word the IOP wrote */
    SignalSema(D_003F8668);
    return r;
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
