/* ee-2.9-991111 matched TU. */
#include "godhand/newlibString.h"
#include "godhand/sceMpeg.h"

__attribute__((section(".text.sceMpegCreate")))
int sceMpegCreate(sceMpeg *mp, unsigned char *work, int size)
{
    MpegDec *sys;
    int rest;
    unsigned int ofs;
    func_003A52F0(work, 0, size);
    sys = (MpegDec *)(((unsigned int)work + 3) / 4 * 4);
    rest = size - ((unsigned char *)sys - work);
    if (rest < (int)sizeof(MpegDec)) {
        _sceMpegError(sys, D_0045E468);
        return 0;
    }
    mp->sys = sys;
    func_0039ADA8(&sys->pool, (unsigned int)(sys + 1), rest - sizeof(MpegDec));
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;
    sys->shownCentreH[0] = 0;
    sys->shownCentreH[1] = 0;
    sys->shownCentreH[2] = 0;
    sys->shownCentreV[0] = 0;
    sys->shownCentreV[1] = 0;
    sys->shownCentreV[2] = 0;
    sys->shownDisplayH = 0;
    sys->shownDisplayV = 0;
    sys->first_picture_structure = 0;
    sys->outBuf = 0;
    sys->maxWidth = 0;
    sys->maxHeight = 0;
    sys->maxMbs = 0;
    sys->unk0FC = 0;
    sys->newPtsState = 0;
    sys->cb[0].func = 0;
    sys->cb[1].func = 0;
    sys->cb[4].func = 0;
    sys->cb[5].func = 0;
    sys->cb[6].func = 0;
    sys->newPts = -1;
    sys->cb[2].func = (MpegCbFunc)func_0039AE50;
    sys->cb[3].func = (MpegCbFunc)func_0039AE78;
    sys->unk060 = _sceMpegAlalcAlloc(sys, &sys->pool, 0x800, 8);
    sys->unk064 = 0;
    sys->buf[0] = 0;
    sys->buf[1] = 0;
    sys->buf[2] = 0;
    sys->interpolate = 0;
    sys->ptsStep = 0;
    sys->lastPts = -1;
    sys->fieldCount = 0;
    sys->oddCount = 0;
    sys->firstFrameNum = 0;
    sys->limitI = -1;
    sys->limitP = -1;
    sys->limitB = -1;
    sys->mp = mp;
    sys->csc = 1;
    _clearOnce(sys);
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);
    sys->fwdFrame = &sys->frame[0];
    sys->bwdFrame = &sys->frame[1];
    sys->auxFrame = &sys->frame[2];
    sys->fwdTop = &sys->top[0];
    sys->bwdTop = &sys->top[1];
    sys->auxTop = &sys->top[2];
    sys->fwdBot = &sys->bot[0];
    sys->bwdBot = &sys->bot[1];
    sys->auxBot = &sys->bot[2];
    func_0039ADC0(&sys->pool);
    sys->max_index = -1;
    sys->base_index = 0;
    sys->wrap_flag = 0;
    ofs = (unsigned int)sys->mcBuf[0] & 0x3F;
    if (ofs != 0) {
        _sceMpegError1(sys, D_0045E418, ofs);
        return 0;
    }
    ofs = (unsigned int)sys->mcBuf[1] & 0x3F;
    if (ofs != 0) {
        _sceMpegError1(sys, D_0045E440, ofs);
        return 0;
    }
    return 1;
}
