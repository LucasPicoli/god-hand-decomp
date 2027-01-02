/* cygnus-2.96 matched TU. */
#include "godhand/Sfd.h"
#include "godhand/sfmpsDec.h"

/* Decode one unit of the system stream at buf: a header, a packet's data, or the bytes before the
 * next start code. len is the bytes up to the end of the ring buffer, room those with the ones at
 * its start. *used gets the bytes to take out, *skip those of them that were passed over.
 * Both are 0 when sfmps_ChkSupply says there isn't enough. Else the functions that take a program
 * stream map and a packet header are set from the handle's conditions, the headers decoded and a
 * system header handed to sfmps_SetMpsRaw.
 * An end code that the conditions say to skip takes 0x800 bytes, and sfmps_Concat counts it when
 * condition 0x31 is set. With no start code at buf the bytes up to the next one are passed over;
 * they don't count in *skip while they are within the prm.f28 bytes after a skipped end code. With
 * no packet header found it takes the headers' bytes, at least one, if the input hasn't ended and
 * len is over prm.f28. Otherwise the packet's data is copied out, and once that is done the
 * headers and the data are taken.
 * Returns sfmps_CopyPketData's result after a packet, else 0 or the error for MPS_DecHd's. */
__attribute__((section(".text.sfmps_DecodeOneUnit")))
int sfmps_DecodeOneUnit(SftimHn *hn, unsigned char *buf, int len, int *used, int *skip, int room)
{
    SfdSjTbl *tbl;
    MpsDec *mps;
    int hdrLen;
    int kind;
    int ended;
    int n;
    int st;
    int r;
    int delim;
    int fn;

    *used = 0;
    *skip = 0;
    tbl = (SfdSjTbl *)hn->ch.sjTbl; /* cast: the handle keeps the address as an int */
    r = 0;
    mps = tbl->mps;
    if (sfmps_ChkSupply(hn, buf, len, room) == 0)
        return 0;
    if (len >= 4)
        delim = MPS_CheckDelim(buf);
    else
        delim = 0;
    fn = GetArrayElemA0C_35A1C8(hn, 0x57);
    MPS_SetPsMapFn(mps, fn, GetArrayElemA0C_35A1C8(hn, 0x58));
    if (GetArrayElemA0C_35A1C8(hn, 0x5B) != 0)
        MPS_SetPesFn(mps, sfmps_pesfn, hn);
    else
        MPS_SetPesFn(mps, 0, 0);
    if (MPS_DecHd(mps, buf, len, &hdrLen, &kind) != 0)
        r = SFLIB_SetErr(hn, 0xFF000D03);
    if (kind & MPS_DELIM_SYSHDR)
        sfmps_SetMpsRaw(hn, mps, buf, len);
    if (kind == MPS_DELIM_END && SFCON_IsEndcodeSkip(hn)) {
        sfmps_Concat(hn);
        *used = 0x800;
        tbl->gap = 0x800;
    } else if (kind == MPS_DELIM_END && SFCON_IsSystemEndcodeSkip(hn)) {
        *used = 0x800;
        tbl->gap = 0x800;
    } else if (delim == 0) {
        sfmps_SkipNext(hn, buf, len, skip);
        *used = *skip;
        if (*skip > 0 && tbl->gap >= 0) {
            if (tbl->gap >= hn->prm.f28) {
                tbl->gap += *skip;
            } else if (tbl->gap + *skip > hn->prm.f28) {
                *skip -= hn->prm.f28 - tbl->gap;
                tbl->gap = hn->prm.f28 + *skip;
            } else {
                tbl->gap += *skip;
                *skip = 0;
            }
        }
    } else if (!(kind & MPS_DELIM_PES)) {
        sfmps_ShortSupply(hn, &ended);
        if (ended == 0 && hn->prm.f28 < len) {
            if (hdrLen > 0) {
                *used = hdrLen;
                *skip = hdrLen;
            } else {
                *used = 1;
                *skip = 1;
            }
        }
    } else {
        r = sfmps_CopyPketData(hn, buf + hdrLen, len - hdrLen, &n, &st);
        if (st == 1)
            *used = hdrLen + n;
        tbl->gap = -1;
    }
    return r;
}
