/* cygnus-2.96 matched TU. */
/* mfCiOptFn1, the memory file system's option query. 0xC9 returns func_00336AC0 (bytes read),
 * 0xCB and 0xCD return mfCiGetFileSize, 0x191 returns 1; 0x12B and every other code return 0,
 * as does a null hn.
 * The cases that do nothing are in the original: func_003332C8, the DVD device's same query, has
 * an arm for each of them (00324040.c), and retail compares with 0x12B here (0x336B54). That 0xC8
 * and 0xCA are listed here too is taken from there; without the empty cases it is 35 for 41
 * instructions. */
#include "godhand/MemFile.h"

__attribute__((section(".text.mfCiOptFn1")))
int mfCiOptFn1(MemFileReader *hn, int id)
{
    int r = 0;

    if (hn == 0)
        return 0;
    switch (id) {
    case 0xC8:
        break;
    case MEMFILE_CTL_TELL:
        r = func_00336AC0(hn);
        break;
    case 0xCA:
        break;
    /* The handle itself is passed (0x336B80), though mfCiGetFileSize reads its argument as the
     * name string (MemFile_readMapHeader; mfci_reset_hn passes hn->fname), hence (char *). */
    case MEMFILE_CTL_SIZE_A:
        r = mfCiGetFileSize((char *)hn);
        break;
    case 0xCC:
        break;
    case MEMFILE_CTL_SIZE_B:
        r = mfCiGetFileSize((char *)hn);    /* (char *): as above */
        break;
    case MEMFILE_CTL_OPEN:
        break;
    case MEMFILE_CTL_QUERY:
        r = 1;
        break;
    }
    return r;
}
