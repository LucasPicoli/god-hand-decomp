/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/CustomIDPanel.h"

__attribute__((section(".text.SetCustomIDDispOneOrAll_1F29C0")))
void SetCustomIDDispOneOrAll_1F29C0(void *a0, int a1, int a2)
{
	CustomIDWork *p;
	int i;

	if (a2 != 0) {
		if (a1 == 0x12) {
			/* (CustomIDWork *): the panel keeps its records from +0x60 */
			p = (CustomIDWork *)((char *)a0 + 0x60);
			for (i = 0x11; i >= 0; i--) {
				CustomIDWork_SetDisp(p, 1);
				p++;
			}
		} else {
			/* (CustomIDWork *): record a1 of those at +0x60 */
			CustomIDWork_SetDisp((CustomIDWork *)((char *)a0 + (a1 * 0x7C + 0x60)), 1);
		}
	} else {
		if (a1 == 0x12) {
			/* (CustomIDWork *): the panel keeps its records from +0x60 */
			p = (CustomIDWork *)((char *)a0 + 0x60);
			for (i = 0x11; i >= 0; i--) {
				CustomIDWork_SetDisp(p, 0);
				p++;
			}
		} else {
			/* (CustomIDWork *): record a1 of those at +0x60 */
			CustomIDWork_SetDisp((CustomIDWork *)((char *)a0 + (a1 * 0x7C + 0x60)), 0);
		}
	}
}
