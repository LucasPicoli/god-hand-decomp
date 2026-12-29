/* cygnus-2.96: read the first sectors of a file into buf; host paths go to the host reader, disc paths
 * are searched and read through libcdvd with progress codes in the history ring. */
#include "godhand/globals.h"
#include "godhand/libcdvd.h"
typedef struct CdlFile {
    unsigned int lsn;                   /* 0x00 */
    unsigned int size;                  /* 0x04 */
    char name[16];                      /* 0x08 */
    unsigned char date[8];              /* 0x18 */
    unsigned int flag;                  /* 0x20 */
} CdlFile;                         /* 0x24 */

typedef struct DrvName {
    char c[5];
} DrvName;

extern int strcasecmp(const char *a, const char *b);
extern int htci_load_flist(char *path, void *buf);
extern void *func_003A52F0(void *dst, int c, int n);
extern void dvci_conv_fname(char *path, char *out);
extern void SRD_SetHistory(int code);
extern int sceCdSync(int mode);
extern int dvCiCdSearchFile(CdlFile *file, char *name);

__attribute__((section(".text.load_flist")))
int load_flist(char *path, void *buf)
{
    CdlFile file;
    sceCdRMode mode;
    char drv[5];

    *(DrvName *)drv = *(DrvName *)path;
    drv[4] = 0;
    if (strcasecmp(drv, D_004544F0) == 0)
        return htci_load_flist(path + 4, buf);
    func_003A52F0(D_003D9EE8, 0, 0x80);
    dvci_conv_fname(path, D_003D9EE8);
    SRD_SetHistory(0x9000);
    while (sceCdSync(1) == 1)
        ;
    SRD_SetHistory(0x9001);
    SRD_SetHistory(0x9100);
    if (dvCiCdSearchFile(&file, D_003D9EE8) == 0) {
        SRD_SetHistory(0x9101);
        return 0;
    }
    SRD_SetHistory(0x9102);
    mode.trycount = 0;
    mode.spindlctrl = 1;
    mode.datapattern = 0;
    mode.pad = 0;
    SRD_SetHistory(0x9200);
    if (sceCdRead(file.lsn, 2, buf, &mode) == 0) {
        SRD_SetHistory(0x9201);
        return 0;
    }
    SRD_SetHistory(0x9202);
    SRD_SetHistory(0x9300);
    while (sceCdSync(1) == 1)
        ;
    SRD_SetHistory(0x9301);
    return 1;
}
