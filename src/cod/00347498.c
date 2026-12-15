/* cygnus-2.96 matched TU. */
#include "godhand/criSj.h"
#include "godhand/criStm.h"
#include "godhand/mwsfHn.h"

extern Sint8 D_00458C98[];      /* "CRITAGS" */
extern Sint8 D_00458CA0[];      /* "CRITAGE" */

/* Search tagSj's data for the "CRITAGS" tag (the AINF tag); a "CRITAGE" tag
 * ends the search. No data on tagSj, or no tag in it: ainf is set and empty. A
 * user buffer: the tag is copied there and tagSj's data is moved back to its
 * free side and the joint reset. No user buffer: ainf points into tagSj and the
 * user SJ is cleared. */
__attribute__((section(".text.mwsftag_GetAinfFromSj")))
void mwsftag_GetAinfFromSj(MwsfHn *mw)
{
    SjChunk ck;
    SjChunk tag;
    SjChunk tmp;
    SjTagRec *ainf;
    SjChunk *usr;
    SjObj *sj;
    int n;

    /* ainf and usr: going through mw instead comes out 3 and 5 instructions short */
    ainf = &mw->ainf;
    sj = mw->tagSj;
    n = sj->vt->getNumData(sj, 1);
    if (n == 0) {
        ainf->ck.data = 0;
        ainf->ck.len = 0;
        ainf->set = SJ_TAG_SET;
        return;
    }
    ck.data = mw->tagBuf;
    ck.len = n;
    if (SJ_SearchTag(&ck, D_00458C98, D_00458CA0, &tag) == 0) {
        ainf->ck.data = 0;
        ainf->ck.len = 0;
        ainf->set = SJ_TAG_SET;
        return;
    }
    usr = &mw->usr;
    if (usr->data != 0) {
        func_003A5148(usr->data, tag.data, tag.len);
        ainf->ck.data = usr->data;
        ainf->ck.len = tag.len;
        ainf->set = SJ_TAG_SET;
        sj->vt->getChunk(sj, 1, 0x7FFFFFFF, &tmp);
        sj->vt->putChunk(sj, 0, &tmp);
        sj->vt->reset(sj);
    } else {
        ainf->ck.data = tag.data;
        ainf->ck.len = tag.len;
        ainf->set = SJ_TAG_SET;
        MWSFTAG_ClearUsrSj(mw);
    }
}
