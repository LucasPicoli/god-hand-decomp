/* include/godhand/sceDir.h - the SDK's host directory calls (sifdev). */
#ifndef GODHAND_SCEDIR_H
#define GODHAND_SCEDIR_H

/* As in ps2sdk's iox_stat.h: the name is 0x40 bytes into the entry (0x386A18). */
typedef struct {
    unsigned int st_mode;               /* 0x00 */
    unsigned int st_attr;               /* 0x04 */
    unsigned int st_size;               /* 0x08 */
    unsigned char st_ctime[8];          /* 0x0C */
    unsigned char st_atime[8];          /* 0x14 */
    unsigned char st_mtime[8];          /* 0x1C */
    unsigned int st_hisize;             /* 0x24 */
    unsigned int st_private[6];         /* 0x28 */
} sce_stat;

typedef char sce_stat_chk_size[(sizeof(sce_stat) == 0x40) ? 1 : -1];

#define FIO_S_IFDIR 0x1000              /* st_mode: a directory (0x386A0C); ps2sdk's name */

typedef struct {
    sce_stat d_stat;                    /* 0x000 */
    char d_name[256];                   /* 0x040 */
    void *d_private;                    /* 0x140 */
} sce_dirent;

#ifdef __cplusplus
extern "C" {
#endif
int sceDopen(const char *name);                 /* a descriptor, negative on failure */
int func_003B5520(int fd, sce_dirent *buf);     /* sceDread: 0 at the end, negative on error */
int func_003B53B8(int fd);                      /* sceDclose */
#ifdef __cplusplus
}
#endif

#endif
