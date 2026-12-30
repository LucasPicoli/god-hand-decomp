/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeKernelFn.h"
#include "godhand/sif.h"
#include "godhand/gameWork.h"

extern unsigned char D_0077C900[];
extern int D_003FA300;
extern int D_003FA304;

typedef struct {
	char	pad[0x24];
	int	server;		/* 0x24 */
} Cd;






__attribute__((section(".text.func_003A11F8")))
int func_003A11F8(void)
{
	int i;

	sceSifInitRpc(0);
	while (1) {
		/* (sceSifClientData *): D_0077C900 is an unsigned char array here */
		if (sceSifBindRpc((sceSifClientData *)D_0077C900, 0x80000701, 0) < 0) {
			func_003B1F28(D_0045E998);
			return -1;
		}
		for (i = 10000; i != -1; i--)
			;
		if (((Cd *)D_0077C900)->server != 0)
			break;
	}
	D_003FA300 = 0;
	D_003FA304 = 0;
	FlushCache(0);
	return 0;
}
