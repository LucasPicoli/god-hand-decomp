/* cygnus-2.96 matched TU. */

/* cygnus-2.96. */
typedef struct SfdAdxtPara {
    int f0;                             /* 0x00 */
    int f4;                             /* 0x04 */
    int f8;                             /* 0x08 rounded up to 32 */
    int fC;                             /* 0x0C */
    int f10;                            /* 0x10 */
    int f14;                            /* 0x14 */
    int f18;                            /* 0x18 rounded up to 32 */
} SfdAdxtPara;

extern SfdAdxtPara D_00760D90;          /* the ADXT parameters SFD hands to its audio */

#define SFD_ALIGN32(n) (((n) + 0x1F) & -0x20)

/* Copy the caller's ADXT parameters, rounding the two sizes up to 32 bytes.
 * Each field is read into a local first: retail loads ahead of the stores to
 * the global, which a direct field copy cannot do (p may alias it). */
__attribute__((section(".text.SFD_SetAdxtPara")))
void SFD_SetAdxtPara(SfdAdxtPara *p)
{
    int size8;
    int size18;
    int v;
    int w;

    v = p->f0;
    size8 = p->f8;
    D_00760D90.f0 = v;
    w = p->f4;
    D_00760D90.f8 = SFD_ALIGN32(size8);
    D_00760D90.f4 = w;
    /* The empty loop note around this read is what lets sched1 put the fC
     * store ahead of the f18 mask, as retail does; the plain read does not. */
    do {
        size18 = p->f18;
    } while (0);
    v = p->fC;
    D_00760D90.fC = v;
    D_00760D90.f18 = SFD_ALIGN32(size18);
    D_00760D90.f10 = p->f10;
    D_00760D90.f14 = p->f14;
}
