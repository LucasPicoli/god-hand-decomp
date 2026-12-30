/* include/godhand/adxInit.h - the init record of the ADX library start-up routines (CRI libadxe, src/cod/003290.c).
 *
 * Field names are ours, taken from the init routine; offsets are exact.
 */
#ifndef GODHAND_ADXINIT_H
#define GODHAND_ADXINIT_H

typedef struct AdxInitCfg {
    const char *fmt;                    /* 0x00 root directory, handed to htCiSetRootDir */
    int mode;                           /* 0x04 handed to htCiSetOpenMode */
    int flagA;                          /* 0x08 nonzero turns Forward331C98_333F60 on */
    int flagB;                          /* 0x0C nonzero turns Forward331CE0_333F80 on */
} AdxInitCfg;

/* The record ADXPS2_SetupDvdFs applies. */
typedef struct AdxDvdCfg {
    char *rootDir;                      /* 0x00 handed to dvCiSetRootDir */
    int unk04;                          /* 0x04 fourth dvCiSetRdMode argument */
    int unk08;                          /* 0x08 first */
    int unk0C;                          /* 0x0C second */
    int unk10;                          /* 0x10 third */
} AdxDvdCfg;

/* ADXRT's version text, read and thrown away as two arrays: "\nADXRT  Ver.3020" (0x10 bytes, no
 * NUL) and " Build:Nov  4 2005 20:08:16\n" (0x1D bytes with its NUL). volatile for that read
 * only. */
extern const volatile char D_003D13D0[0x10];
extern const volatile char D_003D13E0[0x1D];
extern char D_00451F30[];
extern char D_00451F38[];
extern void Obj3290_TrampViaA1_0033F130_90A0(void *a0, void *a1);
extern void **dvCiGetInterface(void);
extern void dvCiSetRdMode(int a, int b, int c, int d);
extern void dvCiSetRootDir(char *dirname); /* DVCI: set the root directory */
extern void ADXPS2_SetupDvdFs(AdxDvdCfg *cfg);

extern int Forward33F130_3292C0(int a0, int a1);
extern char D_00451F50[];
extern char D_00451F58[];
extern void func_00330E70(void *fn, int arg);
extern void cvFsAddDev(char *name, void *fn, int arg);
extern void cvFsSetDefDev(char *name);
extern void htCiSetOpenMode(int mode);
extern void htCiSetRootDir(const char *path);
extern void Forward331C98_333F60(int on);
extern void Forward331CE0_333F80(int on);
extern void **mfCiGetInterface(void);
extern int htCiGetInterface();

#endif
