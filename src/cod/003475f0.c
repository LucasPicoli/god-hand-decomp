/* cygnus-2.96: mwsftag_GetSFXinfFromAinf, searches the stored chunk in ainf for the tag and
 * hands the result to SFX_SetTagInf. */
#include "godhand/mwsfd.h"
extern Sint8 D_00458CE0[];
extern Sint8 D_00458CE8[];
extern void SFX_SetTagInf(void *hn, Sint8 *data, Sint32 len);

__attribute__((section(".text.mwsftag_GetSFXinfFromAinf")))
void mwsftag_GetSFXinfFromAinf(MwsfdHn *mw)
{
    SjTagRec *rec = &mw->ainf;
    SjChunk ck;
    SjChunk tag;
    void *hn;

    hn = mw->sfx;
    if (rec->ck.data == 0) {
        SFX_SetTagInf(hn, 0, 0);
        return;
    }
    ck.data = rec->ck.data;
    ck.len = rec->ck.len;
    if (SJ_SearchTag(&ck, D_00458CE0, D_00458CE8, &tag) == 0)
        SFX_SetTagInf(hn, 0, 0);
    else
        SFX_SetTagInf(hn, tag.data, tag.len);
}
