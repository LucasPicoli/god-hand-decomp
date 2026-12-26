/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/devPath.h"

extern char D_00453010[];
extern int func_003A50B4(const void *s1, const void *s2, unsigned int n);
extern void aixsjd_create_dummy_header(unsigned char *a0);

#define RD_U16_BE(p) (((unsigned int)(p)[0] << 8) | (unsigned int)(p)[1])
#define RD_U32_BE(p) \
    (((unsigned int)(p)[0] << 24) | ((unsigned int)(p)[1] << 16) | \
     ((unsigned int)(p)[2] << 8) | (unsigned int)(p)[3])

/* Parses an AIX container header ('AIXF') into info. Returns -1 when len < 0x1800
 * or the footer signature does not match, 0 (after clearing info via aixsjd_create_dummy_header)
 * when the magic is not 'AIXF', and chunkSize + 8 on success. */
__attribute__((section(".text.aixsjd_parse_file_header")))
int aixsjd_parse_file_header(unsigned char *ptr, int len, AixInfo *info)
{
    unsigned char *p = ptr;
    unsigned int tagLen = strlen(D_00453010);
    unsigned int chunkSize;
    int i;
    int nLoop;

    if (len < 0x1800) {
        return -1;
    }

    if (RD_U32_BE(p) != 0x41495846) {
        aixsjd_create_dummy_header((unsigned char *)info);
        return 0;
    }
    p += 4;

    chunkSize = RD_U32_BE(p);
    p += 4;

    if (func_003A50B4(ptr + (chunkSize - tagLen) + 8, D_00453010, tagLen) != 0) {
        return -1;
    }

    info->f00 = *p++;
    info->f01 = *p++;
    info->f08 = (float)(int)RD_U16_BE(p);
    p += 2;
    {
        /* hdr bound at p + 4, both later steps from it; stepping p by 12 and 8 gives 235 vs 237 words. */
        unsigned int v = RD_U32_BE(p);
        unsigned char *hdr = p + 4;
        info->f04 = (int)v;
        p = hdr;
        p += 8;
        info->nPhrases = (int)RD_U16_BE(p);
        p = hdr + 16;
    }

    for (i = 0; i < info->nPhrases; i++) {
        info->phrases[i].f00 = (int)RD_U32_BE(p);
        p += 4;
        info->phrases[i].f04 = (int)RD_U32_BE(p);
        p += 4;
        info->phrases[i].f08 = (int)RD_U32_BE(p);
        p += 4;
        info->phrases[i].f0C = (int)RD_U32_BE(p);
        p += 4;
    }

    nLoop = (signed char)*p;
    p += 8;
    info->nLoop = nLoop;
    for (i = 0; i < nLoop; i++) {
        info->loops[i].f00 = (short)RD_U16_BE(p);
        p += 2;
        info->loops[i].f02 = (short)RD_U16_BE(p);
        p += 2;
        info->loops[i].f04 = (short)RD_U16_BE(p);
        p += 2;
        info->loops[i].f06 = (short)RD_U16_BE(p);
        p += 2;
    }

    info->nOut = (signed char)*p;
    p += 8;
    for (i = 0; i < info->nOut; i++) {
        info->tracks[i].f04 = (int)RD_U32_BE(p);
        p += 4;
        info->tracks[i].f00 = *p;
        p += 4;
    }

    return (int)chunkSize + 8;
}
