/* ee-2.9-991111 matched TU. */

#include "godhand/libgraph.h"

extern int sceGsPutDispEnv(sceGsDispEnv *disp);
extern int sceGsPutDrawEnv(sceGifTag *giftag);
__attribute__((section(".text.sceGsSwapDBuff")))
int sceGsSwapDBuff(sceGsDBuffDc *db, int id)
{
    int r;
    id = id & 1;
    sceGsPutDispEnv(&db->disp[id]);
    if (id) {
        r = sceGsPutDrawEnv(&db->giftag1);
    } else {
        r = sceGsPutDrawEnv(&db->giftag0);
    }
    return r;
}
