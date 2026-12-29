/* include/godhand/adxf.h - ADXF partition records (CRI libadxe, 0x322C68..0x324858).
 *
 * One AdxfPtInfo is the 0x11C-byte record of a loaded partition table. D_003EB308 holds
 * one pointer per partition id. Field names are ours; offsets are exact.
 */
#ifndef GODHAND_ADXF_H
#define GODHAND_ADXF_H

typedef struct AdxfPtInfo {
    int unk00;                          /* 0x00 */
    int unk04;                          /* 0x04 */
    int unk08;                          /* 0x08 */
    char unk0C[3];                      /* 0x0C */
    signed char type;                   /* 0x0F 1 = packed 32-bit entries */
    char fname[0x100];                  /* 0x10 */
    void *dir;                          /* 0x110 */
    int ofst;                           /* 0x114 */
    int top;                            /* 0x118 also the 16-bit table base */
    int tbl[1];                         /* 0x11C one entry per file */
} AdxfPtInfo;

#define ADXF_PTINFO_SIZE 0x11C

extern AdxfPtInfo *D_003EB308[];

/* One entry of the command history adxf_SetCmdHstry keeps (0x3228C0). */
typedef struct AdxfCmdHstry {
    unsigned char cmd;                  /* 0x00 */
    unsigned char fg;                   /* 0x01 0 on the call that counts it */
    short ncall;                        /* 0x02 */
    int prm[3];                         /* 0x04 */
} AdxfCmdHstry;

#define ADXF_HSTRY_NUM 16

extern AdxfCmdHstry D_003EB710[ADXF_HSTRY_NUM];
extern unsigned short D_003EB810[16];   /* calls of each command */

extern int adxf_ChkPrmPt(int ptid, void *ptinfo);
/* adxf_GetFnameRangeEx inside the lock pair, without the size. */
extern int ADXF_GetFnameRangeEx(int ptid, int flid, char *fname, void **dir, int *ofst, int *fnsct);
/* The file name of a loaded partition's AFS file. */
extern char *func_003247D0(int ptid);
extern int adxf_GetFnameRangeEx(int ptid, int flid, char *fname, void **dir, int *ofst, int *fnsct, int *fsize);

#endif
