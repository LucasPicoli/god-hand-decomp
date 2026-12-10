/* cygnus-2.96 matched TU. */

/* cygnus-2.96, -freorder-blocks dropped */
#include "godhand/criSj.h"
#include "godhand/adxsjd.h"

/* The ADX decoder fields this step reads. */
typedef struct AdxbHdr {
    char unk00[0x14];
    int cbArg;                          /* 0x14 */
    char unk18[0x9A - 0x18];
    short hasDefPrm;                    /* 0x9A nonzero: a headerless stream plays with the default parameters */
    char unk9C[0xE8 - 0x9C];
    int cbOn;                           /* 0xE8 */
} AdxbHdr;

/* The ADX stream-joint decoder, as the header step sees it. */
typedef struct AdxSjdHdrHn {
    char f0;
    char st;                            /* 0x01 step: 2 header done, 4 error */
    char f2;
    char isAhx;                         /* 0x03 set when the header format is 4 */
    AdxbHdr *adxb;                      /* 0x04 */
    SjObj *in;                          /* 0x08 */
    char unk0C[0x58 - 0x0C];
    char hdrCopy[0x40];                 /* 0x58 first 0x40 bytes of a format 2 header */
    int hdrLen;                         /* 0x98 */
} AdxSjdHdrHn;

extern int ADXB_DecodeHeader(AdxbHdr *adxb, Sint8 *p, int len);
extern void ADXB_SetDefPrm(AdxbHdr *adxb);
extern int Obj33C8_GetShort_98(AdxbHdr *adxb);
extern int GetD003E9D5C_33C718(void);
extern void func_0033F1A8(char *msg, char *fn);
extern void SJ_SplitChunk(SjChunk *ck, int len, SjChunk *head, SjChunk *tail);

extern void (*D_003CF9EC)(AdxbHdr *adxb, int arg);
extern char D_00451E48[];
extern char D_00451E68[];
extern char D_00451E88[];
extern char D_00451EA8[];

/* ADX stream-joint header step: skip the zero padding, parse the header,
 * keep its first 0x40 bytes for format 2, and pass the header on (or put
 * it back for formats 10..12, 15 and 20). An odd padding length or a bad
 * header with no default parameters is an error (step 4). */
__attribute__((section(".text.adxsjd_decexec_hdr")))
void adxsjd_decexec_hdr(AdxSjdHdrHn *hn)
{
    SjChunk ck;
    SjChunk head;
    SjObj *in = hn->in;
    AdxbHdr *adxb = hn->adxb;
    int i;
    int n;
    int fmt;

    in->vt->getChunk(in, 1, 0xC800, &ck);
    for (i = 0; i < ck.len && ck.data[i] == 0; i++)
        ;
    if (i % 2 == 1) {
        in->vt->ungetChunk(in, 1, &ck);
        if (GetD003E9D5C_33C718() == 0)
            func_0033F1A8(D_00451E48, D_00451E68);
        hn->st = 4;
        return;
    }
    SJ_SplitChunk(&ck, i, &head, &ck);
    in->vt->putChunk(in, 0, &head);
    if (ck.len < 0x10) {
        in->vt->ungetChunk(in, 1, &ck);
        return;
    }
    n = ADXB_DecodeHeader(adxb, ck.data, ck.len);
    if (n == 0 || ck.len < n) {
        in->vt->ungetChunk(in, 1, &ck);
        return;
    }
    if (n < 0) {
        if (adxb->hasDefPrm != 0) {
            ADXB_SetDefPrm(adxb);
            n = 0;
        } else {
            in->vt->ungetChunk(in, 1, &ck);
            if (GetD003E9D5C_33C718() == 0)
                func_0033F1A8(D_00451E88, D_00451EA8);
            hn->st = 4;
            return;
        }
    }
    hn->hdrLen = n;
    if (Obj33C8_GetShort_98(adxb) == 4)
        hn->isAhx = 1;
    if (Obj33C8_GetShort_98(adxb) == 2)
        func_003A5148(hn->hdrCopy, ck.data, ck.len > 0x40 ? 0x40 : ck.len);
    fmt = Obj33C8_GetShort_98(adxb);
    if ((fmt >= 10 && fmt <= 12) || fmt == 0x14 || fmt == 0xF) {
        in->vt->ungetChunk(in, 1, &ck);
    } else {
        SJ_SplitChunk(&ck, n, &ck, &head);
        in->vt->putChunk(in, 0, &ck);
        in->vt->ungetChunk(in, 1, &head);
    }
    if (adxb->cbOn != 0 && D_003CF9EC != 0)
        D_003CF9EC(adxb, adxb->cbArg);
    hn->st = 2;
}
