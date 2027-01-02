/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionScroll.h"
#include "godhand/cVec.h"
#include "godhand/drawPrim.h"

/* Debug draw of a box body: each of the six faces as its outline, and with fill set 1 as a filled
 * face with a white outline; any other fill draws nothing. Mode 0 colours a face by its kind
 * bits, mode 1 by its colour class, and modes 2..31 by whether its attributes have bit
 * mode - 2; other modes draw nothing. The outline runs through the four corners and back to the
 * first; the fill takes them in strip order 0, 3, 1, 2. D_0041D640 names each face's corners. */
__attribute__((section(".text.func_0012DEF0")))
void func_0012DEF0(cCollisionScrollSolid *self, int mode, int fill)
{
    cVec line[5];
    cVec strip[4];
    cVec *p;
    int i;
    int j;
    unsigned int f;
    unsigned short kind;
    unsigned int lineColor;
    unsigned int fillColor;

    for (f = 0; f < 6; f++) {
        /* The two arrays' constructors, written as in func_0012D3C8. */
        p = line;
        i = 4;
        do {
            CVEC_ZERO(*p);
            p++;
        } while (--i != -1);
        cVec_copy3(&line[0], &self->u.box.corner[D_0041D640[f][0]]);
        cVec_copy3(&line[1], &self->u.box.corner[D_0041D640[f][1]]);
        cVec_copy3(&line[2], &self->u.box.corner[D_0041D640[f][2]]);
        cVec_copy3(&line[3], &self->u.box.corner[D_0041D640[f][3]]);
        cVec_copy3(&line[4], &self->u.box.corner[D_0041D640[f][0]]);

        p = strip;
        j = 3;
        do {
            CVEC_ZERO(*p);
            p++;
        } while (--j != -1);
        cVec_copy3(&strip[0], &self->u.box.corner[D_0041D640[f][0]]);
        cVec_copy3(&strip[1], &self->u.box.corner[D_0041D640[f][3]]);
        cVec_copy3(&strip[2], &self->u.box.corner[D_0041D640[f][1]]);
        cVec_copy3(&strip[3], &self->u.box.corner[D_0041D640[f][2]]);

        switch (mode) {
        case 0:
            kind = self->u.box.face[f].kind;
            if (kind & 1) {
                if (fill == 0) {
                    Draw_Line2(line, 5, 0x80FF0000, 1);
                } else if (fill == 1) {
                    Draw_Line2(line, 5, 0x80FFFFFF, 1);
                    func_001334A8(strip, 1, 0x20FF0000);
                }
            } else if (kind & 2) {
                if (fill == 0) {
                    Draw_Line2(line, 5, 0x80FFFFFF, 1);
                } else if (fill == 1) {
                    Draw_Line2(line, 5, 0x80FFFFFF, 1);
                    func_001334A8(strip, 1, 0x20FFFFFF);
                }
            } else if (kind & 4) {
                if (fill == 0) {
                    Draw_Line2(line, 5, 0x8000FFFF, 1);
                } else if (fill == 1) {
                    Draw_Line2(line, 5, 0x80FFFFFF, 1);
                    func_001334A8(strip, 1, 0x2000FFFF);
                }
            } else {
                if (fill == 0) {
                    Draw_Line2(line, 5, 0x80808080, 1);
                } else if (fill == 1) {
                    Draw_Line2(line, 5, 0x80FFFFFF, 1);
                    func_001334A8(strip, 1, 0x80808080);
                }
            }
            break;
        case 1:
            /* One case for each of the ten classes, as retail's two tables hold 0..9 (sltiu 0xA at
             * 0x12E2F4 and 0x12E378), though 0 and 6..9 have the default's colour. That each has
             * a line of its own, and the white outline goes through lineColor, is our guess: the
             * corners' addresses get their stack slots (0x12DF50 to 0x12DF60) by the function's
             * size. With 0 and 6..9 as labels beside default, or with the white passed to
             * Draw_Line2 directly, 437 for 438 instructions. */
            if (fill == 0) {
                switch (self->u.box.face[f].colorClass) {
                case 0: lineColor = 0x800000FF; break;
                case 1: lineColor = 0x8000FFFF; break;
                case 2: lineColor = 0x80FF0000; break;
                case 3: lineColor = 0x80808080; break;
                case 4: lineColor = 0x8000FF00; break;
                case 5: lineColor = 0x80FFFFFF; break;
                case 6: lineColor = 0x800000FF; break;
                case 7: lineColor = 0x800000FF; break;
                case 8: lineColor = 0x800000FF; break;
                case 9: lineColor = 0x800000FF; break;
                default: lineColor = 0x800000FF; break;
                }
                Draw_Line2(line, 5, lineColor, 1);
            } else if (fill == 1) {
                lineColor = 0x80FFFFFF;
                switch (self->u.box.face[f].colorClass) {
                case 0: fillColor = 0x200000FF; break;
                case 1: fillColor = 0x2000FFFF; break;
                case 2: fillColor = 0x20FF0000; break;
                case 3: fillColor = 0x20808080; break;
                case 4: fillColor = 0x2000FF00; break;
                case 5: fillColor = 0x20FFFFFF; break;
                case 6: fillColor = 0x200000FF; break;
                case 7: fillColor = 0x200000FF; break;
                case 8: fillColor = 0x200000FF; break;
                case 9: fillColor = 0x200000FF; break;
                default: fillColor = 0x200000FF; break;
                }
                Draw_Line2(line, 5, lineColor, 1);
                func_001334A8(strip, 1, fillColor);
            }
            break;
        case 2 ... 31: {
            int n = mode - 2;
            int bits[32];
            /* Copied as func_0012D3C8 does it; an initialised local array would give the unit
             * .rodata of its own. */
            __builtin_memcpy(bits, D_0041D2E0, sizeof(bits));
            if (self->u.box.face[f].attr & bits[n]) {
                if (fill == 0) {
                    Draw_Line2(line, 5, 0x80FFFFFF, 1);
                } else if (fill == 1) {
                    Draw_Line2(line, 5, 0x80FFFFFF, 1);
                    func_001334A8(strip, 1, 0x20FFFFFF);
                }
            } else {
                if (fill == 0) {
                    Draw_Line2(line, 5, 0x800000FF, 1);
                } else if (fill == 1) {
                    Draw_Line2(line, 5, 0x80FFFFFF, 1);
                    func_001334A8(strip, 1, 0x200000FF);
                }
            }
            break;
        }
        }
    }
}
