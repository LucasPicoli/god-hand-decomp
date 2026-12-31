#include "godhand/globals.h"
#include "godhand/pathTable.h"
#include "godhand/libgraph.h"
__attribute__((section(".text.LoadAndWaitReady_1FFBF0")))
void LoadAndWaitReady_1FFBF0(PathTable *self, char *name){
	if (func_00322AF8(0, (int)name, 0, &D_00580D80) == 0) { /* the address as a word */
		self->busy = 1;
		while (func_00323000(0) != 3) {
			sceGsSyncV(0);
		}
		self->busy = 0;
	}
}
