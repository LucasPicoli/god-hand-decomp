/* include/godhand/sif.h - EE side of the SIF: DMA to the IOP and the command packets (0x3B2xxx-0x3B6xxx). */
#ifndef GODHAND_SIF_H
#define GODHAND_SIF_H

/* The uncached alias of an EE address (bit 29 set). */
#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

/* One SIF DMA transfer: size bytes from data (EE) to addr (IOP). */
typedef struct sceSifDmaData {
    void *data;                         /* 0x0 */
    void *addr;                         /* 0x4 */
    int size;                           /* 0x8 */
    int mode;                           /* 0xC SIF_DMA_* */
} sceSifDmaData;

/* The same descriptor as four plain words. _sceSifSendCmd and func_003B2080 fill theirs this way:
 * with sceSifDmaData's pointer fields the stores take another alias set and are scheduled
 * differently. The name is ours. */
typedef struct SifDmaWords {
    unsigned int data;                  /* 0x0 */
    unsigned int addr;                  /* 0x4 */
    unsigned int size;                  /* 0x8 */
    unsigned int mode;                  /* 0xC */
} SifDmaWords;

#define SIF_DMA_INT_O  0x04             /* interrupt the IOP when the transfer ends */
#define SIF_DMA_ERT    0x40             /* end-of-transfer tag */

/* The header every SIF command packet starts with. */
typedef struct sceSifCmdHdr {
    unsigned int psize : 8;             /* 0x0 packet size */
    unsigned int dsize : 24;            /*     size of the data sent with it */
    void *daddr;                        /* 0x4 IOP address of that data */
    unsigned int fcode;                 /* 0x8 command number */
    unsigned int opt;                   /* 0xC */
} sceSifCmdHdr;

/* _sceSifSendCmd mode bits. */
#define SIF_CMD_M_INTR  0x01            /* called from an interrupt handler */
#define SIF_CMD_M_WBDC  0x04            /* write the data back from the data cache first */

/* System command numbers. */
#define SIF_CMD_CHANGE_SADDR 0x80000000 /* tell the IOP where the EE's buffer is */
#define SIF_CMD_INIT_CMD   0x80000002
#define SIF_CMD_RPC_END    0x80000008
#define SIF_CMD_RPC_BIND   0x80000009
#define SIF_CMD_RPC_CALL   0x8000000A
#define SIF_CMD_RPC_RDATA  0x8000000C

/* Registers of SifGetReg and SifSetReg: two hardware ones, then the kernel's own. */
#define SIF_REG_SUBADDR     2           /* the IOP's command buffer, until the EE has stored it */
#define SIF_REG_SMFLAG      4           /* the IOP's status bits */
#define SIF_STAT_CMDINIT    0x20000     /* of SIF_REG_SMFLAG: the IOP side can take commands */
#define SIF_SYSREG_SUBADDR  0x80000000  /* the IOP's command buffer */
#define SIF_SYSREG_MAINADDR 0x80000001  /* the EE's command data */
#define SIF_SYSREG_RPCINIT 0x80000002   /* set once the IOP side of the RPC is up */

#define SIF_RPC_TABLE_LEN  32           /* entries in each RPC packet table */

struct sceSifClientData;
struct sceSifServeData;
struct sceSifQueueData;

/* One packet of the RPC tables. Its command number says which member of u applies; the layouts are
 * those of ps2sdk's sifrpc.c. */
typedef struct sceSifRpcPkt {
    sceSifCmdHdr hdr;                   /* 0x00 */
    unsigned int rec;                   /* 0x10 bit 0: in use; bit 2: from pktTable, whose index is
                                         * in the upper half (_sceRpcGetPacket) */
    struct sceSifRpcPkt *paddr;         /* 0x14 the sender's packet */
    unsigned int pid;                   /* 0x18 */
    struct sceSifClientData *client;    /* 0x1C */
    union {
        struct {
            unsigned int sid;           /* 0x20 the server asked for */
        } bind;
        struct {
            unsigned int fno;           /* 0x20 */
            int ssize;                  /* 0x24 */
            void *recv;                 /* 0x28 */
            int rsize;                  /* 0x2C */
            int rmode;                  /* 0x30 */
            struct sceSifServeData *server; /* 0x34 */
        } call;
        struct {
            void *src;                  /* 0x20 */
            void *dst;                  /* 0x24 */
            int size;                   /* 0x28 */
        } rdata;
        struct {
            unsigned int fcode;         /* 0x20 the command this one ends */
            struct sceSifServeData *server; /* 0x24 */
            void *buff;                 /* 0x28 */
        } bindEnd;
        struct {
            unsigned int fcode;         /* 0x20 */
            void *src;                  /* 0x24 */
            void *dst;                  /* 0x28 */
            int size;                   /* 0x2C */
        } rdataEnd;
    } u;
    int unk38[2];
} sceSifRpcPkt;
typedef char sceSifRpcPkt_size_check[sizeof(sceSifRpcPkt) == 0x40 ? 1 : -1];

/* The caller's side of a bound server. */
typedef struct sceSifClientData {
    sceSifRpcPkt *paddr;                /* 0x00 0 when no call is under way */
    unsigned int pid;                   /* 0x04 */
    int sema;                           /* 0x08 -1 when nobody waits */
    int unk0C;
    unsigned int command;               /* 0x10 */
    void *buff;                         /* 0x14 */
    void *gp;                           /* 0x18 $gp for efunc */
    void (*efunc)(void *);              /* 0x1C called when the call ends */
    void *epara;                        /* 0x20 */
    struct sceSifServeData *server;     /* 0x24 0 until the bind is answered */
} sceSifClientData;
typedef char sceSifClientData_size_check[sizeof(sceSifClientData) == 0x28 ? 1 : -1];

typedef void *(*sceSifRpcFunc)(unsigned int fno, void *data, int size);

/* A registered server. */
typedef struct sceSifServeData {
    unsigned int command;               /* 0x00 the server's id */
    sceSifRpcFunc func;                 /* 0x04 */
    void *buff;                         /* 0x08 */
    int size;                           /* 0x0C */
    sceSifRpcFunc cfunc;                /* 0x10 */
    void *cbuff;                        /* 0x14 */
    int csize;                          /* 0x18 */
    struct sceSifClientData *client;    /* 0x1C */
    sceSifRpcPkt *paddr;                /* 0x20 */
    unsigned int fno;                   /* 0x24 */
    void *receive;                      /* 0x28 */
    int rsize;                          /* 0x2C */
    int rmode;                          /* 0x30 */
    unsigned int rid;                   /* 0x34 */
    struct sceSifServeData *link;       /* 0x38 the queue's next server */
    struct sceSifServeData *next;       /* 0x3C the next one with a request waiting */
    struct sceSifQueueData *base;       /* 0x40 */
} sceSifServeData;
typedef char sceSifServeData_size_check[sizeof(sceSifServeData) == 0x44 ? 1 : -1];

/* A server thread's queue. */
typedef struct sceSifQueueData {
    int key;                            /* 0x00 the thread's id */
    int active;                         /* 0x04 */
    struct sceSifServeData *link;       /* 0x08 its servers */
    struct sceSifServeData *start;      /* 0x0C requests waiting */
    struct sceSifServeData *end;        /* 0x10 */
    struct sceSifQueueData *next;       /* 0x14 */
} sceSifQueueData;
typedef char sceSifQueueData_size_check[sizeof(sceSifQueueData) == 0x18 ? 1 : -1];

/* The RPC layer's state (D_0077FF40). */
typedef struct sceSifRpcState {
    int pid;                            /* 0x00 next packet id */
    void *pktTable;                     /* 0x04 uncached view of D_0077E740 */
    int pktTableLen;                    /* 0x08 */
    int unk0C;
    int unk10;
    void *rdataTable;                   /* 0x14 uncached view of D_0077EF40 */
    int rdataTableLen;                  /* 0x18 */
    void *clientTable;                  /* 0x1C uncached view of D_0077F740 */
    int clientTableLen;                 /* 0x20 */
    int rdataTableIdx;                  /* 0x24 */
    sceSifQueueData *activeQueue;       /* 0x28 */
} sceSifRpcState;

/* One command handler slot. */
typedef struct SifCmdHandlerData {
    void (*func)(void *pkt, void *data);    /* 0x0 */
    void *data;                         /* 0x4 */
    void *gp;                           /* 0x8 */
} SifCmdHandlerData;

/* The command state sceSifInitCmd sets up; the layout is that of ps2sdk's sifcmd.c. */
typedef struct SifCmdData {
    void *pktbuf;                       /* 0x00 where packets from the IOP arrive (0x3B2720) */
    void *unk04;                        /* 0x04 */
    void *iopbuf;                       /* 0x08 IOP address of the command buffer (0x3B2380) */
    SifCmdHandlerData *sys_cmd_handlers;    /* 0x0C */
    int sys_cmd_handlers_max;           /* 0x10 */
    SifCmdHandlerData *usr_cmd_handlers;    /* 0x14 */
    int usr_cmd_handlers_max;           /* 0x18 */
    int *sregs;                         /* 0x1C */
} SifCmdData;
typedef char SifCmdData_size_check[sizeof(SifCmdData) == 0x20 ? 1 : -1];

/* The packet that gives the other side a command buffer's address: commands 0x80000000 and
 * 0x80000002, 0x14 bytes (0x3B2398, 0x3B2428). */
typedef struct SifInitPkt {
    sceSifCmdHdr hdr;                   /* 0x00 */
    void *buf;                          /* 0x10 */
} SifInitPkt;

/* The packet of command 0x80000001: set a software register. */
typedef struct SifSregPkt {
    sceSifCmdHdr hdr;                   /* 0x00 */
    int reg;                            /* 0x10 */
    int val;                            /* 0x14 */
} SifSregPkt;

extern SifCmdData D_0077E518;
extern char D_0077E440[0x80];           /* packets from the IOP arrive here */
extern char D_0077E4C0[0x40];
extern SifInitPkt D_0077E500;           /* what sceSifInitCmd sends */
extern SifCmdHandlerData D_0077E540[32];    /* the system command handlers */
extern char D_00460040[];               /* the 16-byte packet func_003B2080 sends */
extern int D_003FAE54;                  /* nonzero once sceSifInitRpc has run */
extern char D_0077E740[SIF_RPC_TABLE_LEN * 64];    /* RPC packet table */
extern char D_0077EF40[SIF_RPC_TABLE_LEN * 64];    /* RPC receive-data table */
extern char D_0077F740[SIF_RPC_TABLE_LEN * 64];    /* RPC client table */
extern sceSifRpcState D_0077FF40;

/* Copy the n transfers of list (fewer than 32) and add one sending D_00460040 to the IOP's command
 * buffer. */
unsigned int func_003B2080(sceSifDmaData *list, int n, int intr);
unsigned int SifSetDma(sceSifDmaData *dma, int count);
unsigned int isceSifSetDma(sceSifDmaData *dma, int count);
unsigned int SifGetReg(unsigned int reg);
int SifSetReg(unsigned int reg, unsigned int val);
void func_003B2850(void *p, int size);  /* sceSifWriteBackDCache */
void sceSifInitCmd(void);
void SifSetDChain(void);                /* start the DMA channel that receives from the IOP */
int _sceSifCmdIntrHdlr(int chan);       /* that channel's interrupt handler (0x3B2708) */
/* System command handlers 0 (take the IOP's buffer address) and 1 (set a software register). */
void func_003B2048(void *pkt, void *data);
void func_003B2028(void *pkt, void *data);
int func_003B2058(int reg);             /* sceSifGetSreg */
void sceSifAddCmdHandler(unsigned int fid, void *func, void *data);
/* RPC command handlers, as sceSifAddCmdHandler calls them: the packet, then the handler's data. */
void _request_end(void *pkt, void *data);
void _request_bind(void *pkt, void *data);
void _request_call(void *pkt, void *data);
void _request_rdata(void *pkt, void *data);

unsigned int _sceSifSendCmd(unsigned int fid, int mode, void *pkt, int pktsize, void *src, void *dest, int size);
void sceSifInitRpc(int mode);
unsigned int sceSifSendCmd(unsigned int fid, void *pkt, int pktsize, void *src, void *dest, int size);
/* sceSifSendCmd for interrupt handlers. */
unsigned int isceSifSendCmd(unsigned int fid, void *pkt, int pktsize, void *src, void *dest,
                            int size);
/* Bind cd to server sid; mode bit 0 doesn't wait. 0, or negative when it failed. */
int sceSifBindRpc(sceSifClientData *cd, unsigned int sid, unsigned int mode);
/* Call function fno of the bound server; mode bit 0 doesn't wait, bit 1 leaves the cache alone. */
int sceSifCallRpc(sceSifClientData *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *recv, int rsize, void (*efunc)(void *), void *epara);

/* The IOP's reboot (0x3B6240..0x3B6290), and the services reset around it. */
/* Restart the IOP with the module image name; 0 when name is too long or the request fails. */
int sceSifRebootIop(const char *name);
/* Send the IOP the reset request arg. */
int sceSifResetIop(char *arg, int mode);
int sceSifSyncIop(void);                /* nonzero once the IOP is back up */
void sceSifExitRpc(void);
int sceSifLoadFileReset(void);
int sceSifInitIopHeap(void);
/* The game's own: reboot the IOP and set its services up again. */
void func_002BE028(void);

extern char D_00460340[];               /* "rom0:UDNL ", the reboot request's prefix */
extern char D_00460350[];               /* "too long parameter '%s'\n" */
extern char D_0044C008[];               /* "cdrom0:\\MODULES\\IOPRP310.IMG;1" */
extern char D_0044C028[];               /* "Error:sceSifInitIopHeap Error\n" */

/* A free packet of pktTable, marked as in use, or 0; and give one back. */
sceSifRpcPkt *_sceRpcGetPacket(sceSifRpcState *s);
void func_003B2B70(sceSifRpcPkt *pkt);  /* _sceRpcFreePacket */

/* The next receive-data slot of the RPC tables, cycling through rdataTableLen slots. */
void *_sceRpcGetFPacket(sceSifRpcState *s);
/* Slot i of the client table, or _sceRpcGetFPacket's when i is outside it. */
void *_sceRpcGetFPacket2(sceSifRpcState *s, int i);
/* The registered server with this id, or 0. */
sceSifServeData *_search_svdata(unsigned int sid, sceSifRpcState *s);

#endif
