#include "godhand/globals.h"
typedef struct {
    int unk0;
    int unk4;
} FileLoc;

typedef struct {
    int unk0;
    int unk4;
} FileLocTbl;

extern FileLocTbl D_003D9DC0;
extern int func_003A5678(char *, char *);
extern void ADXPS2_PrintfErr(char *, int);
extern int dvci_is_lsn_access_fname(char *);
extern int dvci_get_adr_size(char *, int *, int *);
extern void func_00333A10(FileLoc *, char *, void *, int);

__attribute__((section(".text.dvci_get_fstate")))
int dvci_get_fstate(char *name, FileLoc *res)
{
    int buf[2];

    if (func_003A5678(D_004545B0, name) == 0) {
        res->unk4 = -1;
        res->unk0 = 0;
        ADXPS2_PrintfErr(D_004545B8, 0x2E);
        return 1;
    }
    if (dvci_is_lsn_access_fname(name) == 1) {
        dvci_get_adr_size(name, &buf[0], &buf[1]);
        res->unk0 = buf[0];
        res->unk4 = buf[1] << 11;
        return 0;
    }
    res->unk0 = 0;
    res->unk4 = 0;
    if (D_003D9DC0.unk0 != 0) {
        func_00333A10(res, name, (void *)D_003D9DC0.unk0, D_003D9DC0.unk4);
    }
    return 0;
}
