/* cygnus-2.96 matched TU. */
#include "godhand/criFs.h"

extern void getDefDev(char *path);
extern void addDevName(char *dev, char *path);
extern char *getDevice(char *name);


__attribute__((section(".text.variousProc")))
CvFsDevIf *variousProc(char *path, char *out, const char *src)
{
    CvFsDevIf *dev;

    if (*path == 0) {
        getDefDev(path);
        if (*path == 0) return 0;
    }
    addDevName(path, out);
    /* getDevice returns the table as char * (00330480.c) */
    dev = (CvFsDevIf *)getDevice(path);
    if (dev == 0) {
        getDefDev(path);
        dev = (CvFsDevIf *)getDevice(path);    /* as above */
        if (dev == 0) return 0;
        func_003A57C4(out, src);
    }
    return dev;
}
