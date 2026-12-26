/* cygnus-2.96 matched TU. */
#include "godhand/criFs.h"
#include "godhand/devPath.h"
#include "godhand/globals.h"

extern struct FL_htci D_003D9DC0;
extern struct FL_htci2 D_003DA380;

struct B4_htci { char b[4]; };

__attribute__((section(".text.htci_is_bgn_host")))
int htci_is_bgn_host(char *fname)
{
    char buf[6];

    func_003A52F0(buf, 0, 6);
    *(struct B4_htci *)buf = *(struct B4_htci *)fname;
    buf[5] = 0;
    return func_003A5678(buf, D_004549F8) == 0;
}

/* Builds the path to open for name in path. Without a ':' in name's first 16 characters, path
 * starts with the device prefix. If that is on the host, the root directory follows, then a '/'
 * unless the root directory ends in a slash or name starts with one. Then comes name, and every
 * '\' becomes '/'.
 * For an empty root directory the byte before D_003DA398 is tested instead of its last character,
 * and 0 there adds no '/' (0x334DD8, 0x334DEC). */
__attribute__((section(".text.htci_conv_fname")))
void htci_conv_fname(const char *name, char *path)
{
    int i, n;

    path[0] = 0;
    if (htci_is_inc_colon(name) == 0)
        func_003A57C4(path, D_003DA4A0);
    /* == 1 as retail compares (0x334DA8): without it, 67 for 69 instructions */
    if (htci_is_bgn_host(path) == 1) {
        func_003A53A8(path, D_003DA398);
        /* n: with strlen called in each test, 83 for 69 instructions */
        n = strlen(D_003DA398);
        if (D_003DA398[n - 1] != '\\' && D_003DA398[n - 1] != '/' && D_003DA398[n - 1] != 0
            && name[0] != '\\' && name[0] != '/')
            func_003A53A8(path, D_00454A00);
    }
    func_003A53A8(path, name);
    /* n: with strlen called in the loop's test, 68 for 69 instructions */
    n = strlen(path);
    for (i = 0; i < n; i++) {
        if (path[i] == '\\')
            path[i] = '/';
    }
}

struct FL_htci { char *tbl; int num; int f8; int fC; };


__attribute__((section(".text.func_00333A10")))
void func_00333A10(int *out, char *name, char *tbl, int num)
{
    int i;

    for (i = 0; i < num; i++) {
        if (func_003334C8(name, tbl + ((D_003D9DC0.f8 << 3) + (D_003D9DC0.fC * i + i))) == 0) {
            out[0] = ((int *)tbl)[i * 2];
            out[1] = ((int *)tbl)[i * 2 + 1];
            return;
        }
    }
    out[0] = 0;
    out[1] = 0;
}

struct FL_htci2 { char *tbl; int num; int f8; int fC; };


__attribute__((section(".text.func_003350F0")))
void func_003350F0(int *out, char *name, char *tbl, int num)
{
    int i;

    for (i = 0; i < num; i++) {
        if (func_00334EF0(name, tbl + ((D_003DA380.f8 << 3) + (D_003DA380.fC * i + i))) == 0) {
            out[0] = ((int *)tbl)[i * 2];
            out[1] = ((int *)tbl)[i * 2 + 1];
            return;
        }
    }
    out[0] = 0;
    out[1] = 0;
}
