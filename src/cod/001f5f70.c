/* sn-2.95.3-136: func_001F5F70, per-frame update of a menu screen: runs the current state's handler,
 * jumps to state 2 on pad bit 0x20000000, then keeps the screen's BGM event playing once its delay runs out. */
#include "godhand/cSnd.h"
#include "godhand/JukeBox.h"

extern cPmf D_003BF0F8[];
extern unsigned long D_00747640;
extern void func_001F6758(JukeBoxObj *s);
extern void CustomID_toggleBit29(JukeBoxObj *s);
extern int cSnd_BgmEvIsPlaying(void *snd, int ev);

__attribute__((section(".text.func_001F5F70")))
void func_001F5F70(JukeBoxObj *s)
{
    D_003BF0F8[s->state].u.pfn((char *)s + D_003BF0F8[s->state].delta);
    if (D_00747640 & 0x20000000) {
        s->step = 0;
        s->state = 2;
        s->stepArg = 0;
    }
    func_001F6680(s);
    func_001F6758(s);
    CustomID_toggleBit29(s);
    if (--s->delay < 0) {
        if (s->bgmFirst != 0) {
            if (s->bgmEvent != -2) {
                s->bgmFirst = 0;
                cSnd_BgmEventStart(&D_005FEE00, s->bgmEvent, 0, 0);
            }
        } else if (s->bgmEvent != -2 && cSnd_BgmEvIsPlaying(&D_005FEE00, s->bgmEvent) == 0) {
            cSnd_BgmEventStart(&D_005FEE00, s->bgmEvent, 0, 0);
        }
    }
}
