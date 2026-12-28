/* include/godhand/criFs.h - CRI host file system: root and device paths, the path built for a file
 * name, and the file list (cygnus code at 0x333C00 and 0x334CA0..0x335334). */
#ifndef GODHAND_CRIFS_H
#define GODHAND_CRIFS_H

extern char D_003DA250[];         /* the path htCiIsExistFile, htCiGetFileSize64 and htCiOpen
                                   * build with htci_conv_fname */
extern char D_003DA398[];         /* root directory path */
extern char D_003DA4A0[];         /* device prefix */
extern const char D_00454A00[];   /* "/" */
extern const char D_00454BB0[];   /* "host:" */

/* Copies src to dst (strcpy). */
extern char *func_003A57C4(char *dst, const char *src);
/* Appends src to dst (strcat). */
extern char *func_003A53A8(char *dst, const char *src);

/* What the file lookup at 0x333C00 fills in (0x30 bytes). */
typedef struct CriFileStat {
    int unk00;
    int found;                  /* 0x04 nonzero once the file is located */
    char unk08[0x30 - 0x08];
} CriFileStat;

/* 1 if one of name's first 16 characters is ':' (0x334CB8), else 0. */
extern int htci_is_inc_colon(const char *name);
/* 1 if fname starts with "host", else 0. */
extern int htci_is_bgn_host(char *fname);
/* Looks name up in the file list: out[0] is its file descriptor and out[1] its size, both 0 when
 * it isn't listed. */
extern void htci_get_finf(char *name, int *out);
/* Builds the path to open for name in path. */
extern void htci_conv_fname(const char *name, char *path);

#endif /* GODHAND_CRIFS_H */
