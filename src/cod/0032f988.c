/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"

/* Our guess: the reader, returning the header size it walked, or -1 when that is not one header. */
static inline int read_packet_header(unsigned char *ptr, AixHdr *hdr)
{
    unsigned char *p = ptr;

    hdr->id = RD_U32_BE(p);
    p += 4;
    hdr->size = RD_U32_BE(p);
    p += 4;
    hdr->trno = *p++;
    hdr->unk09 = *p++;
    hdr->len = RD_U16_BE(p);
    p += 2;
    hdr->unk0C = RD_U32_BE(p);
    p += 4;
    if (p - ptr != sizeof(AixHdr)) {
        return -1;
    }
    return p - ptr;
}

/* Read the header of one AIX packet into hdr. Returns its size, or 0 when len is short. */
__attribute__((section(".text.aixsjd_parse_packet_header")))
int aixsjd_parse_packet_header(unsigned char *ptr, unsigned int len, AixHdr *hdr)
{
    int n;

    if (len < sizeof(AixHdr)) {
        return 0;
    }
    n = read_packet_header(ptr, hdr);
    /* Our guess: a check that can never fail, so it and its call are compiled out. Retail has two
     * traces of a lost call: ra is saved in a function with no call (0x32F994), and nothing reads
     * the message at 0x453048, "E2003043001 : Packet header parsing failed.". */
    if (n == -1) {
        Obj33F8_Tramp_0033F130_FCB0(D_00453048);
        return 0;
    }
    return n;
}
