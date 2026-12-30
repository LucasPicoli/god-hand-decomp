/* cygnus-2.96: SFH_AnlyHdrToolVer, reports the newer of the stream header version and the tool version string. */
#include "godhand/sfh.h"
typedef struct {
    char unk0[0x18];
    unsigned char major;
    unsigned char minor;
} StmVer;

extern int SFH_AnlyHdrToolInf(SfhObj *hn, char *out);
extern int getToolVer(char *str, int *maj, int *min);

__attribute__((section(".text.SFH_AnlyHdrToolVer")))
int SFH_AnlyHdrToolVer(SfhObj *hn, int *maj, int *min)
{
    char buf[0x30];
    int tmaj;
    int tmin;
    StmVer *v;
    int hmaj;
    int hmin;

    *maj = 0;
    v = (StmVer *)(hn->buf + 0x20);
    *min = 0;
    if (SFH_AnlyHdrToolInf(hn, buf) == 0)
        return 0;
    hmaj = v->major;
    hmin = v->minor;
    if (getToolVer(buf, &tmaj, &tmin) == 0)
        return 0;
    if (hmaj * 100 + hmin >= tmaj * 100 + tmin) {
        *maj = hmaj;
        *min = hmin;
    } else {
        *maj = tmaj;
        *min = tmin;
    }
    return 1;
}
