/* cygnus-2.96: ADXF load start: check the arguments, open the file by name or by partition and index,
 * fill the load record and start adxf_ReadNw. */
#include "godhand/adxf.h"
#include "godhand/criSj.h"
#include "godhand/globals.h"
#include "godhand/newlibString.h"

extern void adxf_Close(int);
extern int func_00323960(int, int);
extern int adxf_OpenRange(int, int, int, int);
extern void func_003A5DA0(char *, char *, int);
extern int adxf_ReadNw(int, int, int);

__attribute__((section(".text.func_00322C68")))
int func_00322C68(int id, int pt, int index, int fname, int dir, int ofst, int unk6, AdxfPtInfo *w,
                  int buf, int size, int type)
{
    int x4, x8, xC;
    int r;
    int n;

    if (D_003EB840 == 2) {
        func_0033F130(D_004513F8);
        return -1;
    }
    if (D_003EB838) {
        adxf_Close(D_003EB838);
        D_003EB838 = 0;
    }
    D_003EB83C = -1;
    D_003EB840 = 1;
    if (buf == 0) {
        func_0033F130(D_00451438);
        D_003EB840 = 4;
        return -3;
    }
    if (size <= 0) {
        func_0033F130(D_00451468);
        D_003EB840 = 4;
        return -3;
    }
    r = adxf_ChkPrmPt(id, w);
    if (r < 0) {
        D_003EB840 = 4;
        return r;
    }
    if (D_003EB83C >= 0) {
        func_0033F130(D_00451490);
        D_003EB840 = 4;
        return -1;
    }
    D_003EB840 = 2;
    D_003EB83C = id;
    D_003EB834 = 0;
    func_003A52F0(w, 0, ADXF_PTINFO_SIZE);
    /* An int-typed store keeps retail's order: typed, the scheduler floats the next store above it. */
    ((unsigned int *)D_003EB308)[id] = (unsigned int)w;
    w->unk00 = 0;
    if (fname == 0) {
        D_003EB838 = func_00323960(pt, index);
        if (D_003EB838 == 0) {
            func_0033F130(D_004514C0);
            D_003EB840 = 4;
            return -1;
        }
        r = adxf_GetFnameRangeEx(pt, index, w->fname, (void **)&dir, &x4, &x8, &xC);
        if (r < 0) {
            D_003EB840 = 4;
            return r;
        }
        w->ofst = x4;
    } else {
        D_003EB838 = adxf_OpenRange(fname, dir, ofst, unk6);
        if (D_003EB838 == 0) {
            func_0033F130(D_004514C0);
            D_003EB840 = 4;
            return -1;
        }
        func_003A5DA0(w->fname, (char *)fname, 0x100);
        w->ofst = ofst;
    }
    w->unk0C[2] = 0;
    w->type = type;
    n = size / 2048;
    w->dir = (void *)dir;
    D_003C5298 = buf;
    D_003C529C = n;
    r = adxf_ReadNw(D_003EB838, n, buf);
    if (r < 0) {
        adxf_Close(D_003EB838);
        D_003EB840 = 4;
        return r;
    }
    w->unk08 = 0;
    return 0;
}
