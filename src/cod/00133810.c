/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/newlibStdio.h"

extern int write(int, char *, int);
extern void SetField_0_4_8_31EEA8(void *a, void *b, void *c);
extern int D_007859B8;
extern void func_0031EEC8(void *a, void *b);

__attribute__((section(".text.vsprintf")))
int vsprintf(char *buf, const char *fmt, va_list args)
{
    int ret;
    FILE f;

    f._p = (unsigned char *)buf;
    f._w = 0x7FFFFFFF;
    f._flags = __SSTR | __SWR;
    f._bf._base = (unsigned char *)buf;
    f._bf._size = 0x7FFFFFFF;
    f._data = _REENT;
    ret = vfprintf(&f, fmt, args);
    *f._p = 0;
    return ret;
}

__attribute__((section(".text.func_003AE128")))
int func_003AE128(int *errp, int fd, char *buf, int n) {
    int ret;
    D_0077DB88 = 0;
    ret = write(fd, buf, n);
    if (ret == -1) {
        int e;
        e = D_0077DB88;
        if (e != 0) {
            *errp = e;
        }
    }
    return ret;
}

__attribute__((section(".text.func_003AE008")))
int func_003AE008(int *errp, int fd, char *buf, int n) {
    int ret;
    D_0077DB88 = 0;
    ret = func_003B0390(fd, buf, n);
    if (ret == -1) {
        int e;
        e = D_0077DB88;
        if (e != 0) {
            *errp = e;
        }
    }
    return ret;
}

__attribute__((section(".text.func_001A82F8")))
void *func_001A82F8(void)
{
    if (D_00785FB8 == 0) {
        func_001BD528();
        SetField_0_4_8_31EEA8(&D_00785FB8, &D_00427740, &D_007859B8);
    }
    return &D_00785FB8;
}

__attribute__((section(".text.func_00133810")))
void *func_00133810(void)
{
    if (D_00785528 == 0) {
        if (D_00460D00 == 0) {
            func_0031EEC8(&D_00460D00, &D_0041D5D0);
        }
        SetField_0_4_8_31EEA8(&D_00785528, &D_0041D5E8, &D_00460D00);
    }
    return &D_00785528;
}
