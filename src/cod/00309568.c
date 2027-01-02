/* sn-2.95.3-136 matched TU. */
#include "godhand/GsImageObj.h"
#include "godhand/gameWork.h"
#include "godhand/gsStoreImage.h"
#include "godhand/tim2.h"

/* Uploads the CLUT of the TIM2 picture pic to GS memory from CLUT block n on, fills in the CLUT
 * fields of its TEX0 and returns the first block after it. A CLUT already in the GS's layout goes
 * up 256 colours at a time, 16 pixels wide; the other kinds go up 16 colours at a time, as 8x2
 * pieces set side by side in pairs. Returns n when the picture has no CLUT, is of no kind here, or
 * has a 24-bit CLUT in the GS's layout. */
__attribute__((section(".text.func_00309568")))
int func_00309568(Tim2PicHdr *pic, int n)
{
    sceGsLoadImage load;
    int psm;
    char *data;
    int i;
    int step;
    int left;
    int rows;
    int pos;

    if (pic->clutType == 0)
        return n;
    if ((pic->clutType & 0x3F) == 1)
        psm = GS_PSM_CT16;
    else if ((pic->clutType & 0x3F) == 2)
        psm = GS_PSM_CT24;
    else
        psm = GS_PSM_CT32;
    pic->tex0.CPSM = psm;
    pic->tex0.CSM = 0;
    pic->tex0.CSA = 0;
    pic->tex0.CLD = 1;
    pic->tex0.CBP = func_0030A298(n);
    data = (char *)pic + pic->headerSize + pic->imageSize;  /* (char *): sizes in bytes */
    switch ((pic->clutType << 8) | pic->imageType) {
    case 0x4104:
    case 0x4204:
    case 0x4304:
    case 0x105:
    case 0x205:
    case 0x305:
        switch (psm) {
        case GS_PSM_CT32:
            step = 0x400;
            break;
        case GS_PSM_CT16:
        case GS_PSM_CT16S:
            step = 0x200;
            break;
        default:
            return n;
        }
        for (i = 0; i < pic->clutColors; i += 0x100) {
            left = pic->clutColors - i;
            if (left < 0x100)
                rows = left / 16;
            else
                rows = 16;
            sceGsSetDefLoadImage(&load, func_0030A298(n), 1, psm, 0, 0, 16, rows);
            if (!(D_00747A24 & GAMEWORK_IN_INTERRUPT))
                FlushCache(0);
            else
                iFlushCache(0);
            sceGsExecLoadImage(&load, data);
            sceGsSyncPath(0, 0);
            n++;
            /* (short): a guess. Retail copies the step to a register of its own before the loop
             * (0x3097F0), which a narrowing leaves behind. As an int: 282 for 283 instructions. */
            data += (short)step;
        }
        break;
    case 0x104:
    case 0x204:
    case 0x304:
    case 0x8104:
    case 0x8204:
    case 0x8304:
    case 0x8105:
    case 0x8205:
    case 0x8305:
        for (i = 0; i < pic->clutColors / 16; i++) {
            pos = i & 0xF;
            sceGsSetDefLoadImage(&load, func_0030A298(n + i / 16), 1, psm, (i & 1) * 8,
                                 (pos >> 1) * 2, 8, 2);
            FlushCache(0);
            sceGsExecLoadImage(&load, data);
            sceGsSyncPath(0, 0);
            if ((pic->clutType & 0x3F) == 1)
                data += 0x20;
            else if ((pic->clutType & 0x3F) == 2)
                data += 0x30;
            else
                data += 0x40;
        }
        n += (pic->clutColors + 0xFF) / 256;
        break;
    }
    return n;
}
