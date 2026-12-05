/* ee-2.9-991111 matched TU. */
#include "godhand/criStm.h"
#include "godhand/eeKernel.h"
#include "godhand/sif.h"

/* The read reply after the 0x14-byte header: the unaligned head and tail
 * byte counts, the caller's buffers and the bytes. The record and command
 * names are ours; retail doesn't name them. */
typedef struct {
    int ssize;
    int esize;
    char *sbuf;
    char *ebuf;
    char sbuffer[64];
    char ebuffer[64];
} sceFsReadData;
typedef char sceFsReadData_size_check[sizeof(sceFsReadData) == 0x90 ? 1 : -1];

#define SCEFS_CMD_READ     2
#define SCEFS_CMD_DREAD    11
#define SCEFS_CMD_GETSTAT  12

extern int D_003FAEE0;
extern int D_003FAED8;
extern char D_00780C40[][0x440];
extern volatile int D_003FAE58[32];   /* semaphore slots, shared with the threads that
                                       * wait on them; without volatile the body is 3
                                       * instructions short (234 for 237) */

/* The handler of SIF command 0x80000011 (sceFsInit registers it). Stores the
 * reply buffer's index in D_003FAED8 (the packet's opt when D_003FAEE0 is set,
 * else 0), copies the result to the caller when the semaphore is not
 * negative, then by command: 2 (read) copies the unaligned head and tail
 * bytes to the cached and uncached buffers, 11 copies 0x144 bytes when the
 * result is positive, 12 copies 0x40 bytes, 23/25/26 copy a length-prefixed
 * reply of at most 0x400 bytes. A negative semaphore is a request slot,
 * freed in D_003FAE58; otherwise the semaphore is signalled with iSignalSema.
 * data is not read. */
__attribute__((section(".text._sceFs_Rcv_Intr")))
void _sceFs_Rcv_Intr(void *pkt, void *data)
{
    sceSifCmdHdr *hdr = pkt;
    int sema;
    int cmd;
    int *result;
    unsigned int resultSize;
    char *dst;
    unsigned int len;
    char *rcv;
    sceFsReadData *rd;
    char *buf;
    char *ubuf;
    int i;

    D_003FAED8 = (D_003FAEE0 != 0) ? hdr->opt : 0;
    rcv = UNCACHED(D_00780C40[D_003FAED8]);
    /* The reply words are copied with memcpy: retail reads each with an
     * lwl/lwr pair (0x3B3AFC-0x3B3B30), and the block copies below with
     * ldl/ldr (0x3B3C60, 0x3B3D18). Plain word reads are 15 instructions
     * short (222 for 237); one 16-byte header record copied at once is 7
     * short (230 for 237). */
    __builtin_memcpy(&sema, rcv, sizeof(sema));
    __builtin_memcpy(&cmd, rcv + 4, sizeof(cmd));
    __builtin_memcpy(&result, rcv + 8, sizeof(result));
    __builtin_memcpy(&resultSize, rcv + 0xC, sizeof(resultSize));
    if (sema >= 0) {
        func_003A5148(result, rcv + 0x10, resultSize);
    }
    switch (cmd) {
    case SCEFS_CMD_READ:
        rd = (sceFsReadData *)(rcv + 0x14);
        if (rd->ssize > 0) {    /* retail tests the size here and in the loop
                                 * (blez at 0x3B3B84, 0x3B3B98); without this test the
                                 * body is the same size, 8 instructions differ */
            buf = rd->sbuf;
            ubuf = UNCACHED(buf);
            for (i = 0; i < rd->ssize; i++) {
                buf[i] = ubuf[i] = rd->sbuffer[i];
            }
        }
        if (rd->esize > 0) {    /* tested twice too (0x3B3BD4, 0x3B3BE4); without
                                 * it 2 instructions short (235 for 237) */
            buf = rd->ebuf;
            ubuf = UNCACHED(buf);
            for (i = 0; i < rd->esize; i++) {
                buf[i] = ubuf[i] = rd->ebuffer[i];
            }
        }
        break;
    case SCEFS_CMD_DREAD:
        if (*result > 0) {
            __builtin_memcpy(&dst, rcv + 0x14, sizeof(dst));
            __builtin_memcpy(dst, rcv + 0x18, 0x144);
        }
        break;
    case SCEFS_CMD_GETSTAT:
        __builtin_memcpy(&dst, rcv + 0x14, sizeof(dst));
        __builtin_memcpy(dst, rcv + 0x18, 0x40);
        break;
    case 23:    /* the three commands with a length-prefixed reply */
    case 25:
    case 26:
        __builtin_memcpy(&dst, rcv + 0x14, sizeof(dst));
        __builtin_memcpy(&len, rcv + 0x18, sizeof(len));
        if (len > 0x400) {
            len = 0x400;
        }
        func_003A5148(dst, rcv + 0x1C, len);
        break;
    }
    if (sema < 0) {
        sema = -sema;
        for (i = 0; i < 32; i++) {
            if (D_003FAE58[i] == sema) {
                D_003FAE58[i] = -1;
                break;
            }
        }
    } else {
        iSignalSema(sema);
    }
}
