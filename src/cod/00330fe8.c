/* cygnus-2.96 matched TU. */

extern void srd_reset_obj(void);
extern void MWSFSVM_Error(char *msg);
extern int MWSFD_GetReqSvrBdrLib(void);
extern int mwsfd_ExecSvrHndl(int *hn);

/* cri_srd.c SRD_Create. cygnus-2.96 with -freorder-blocks dropped. */

typedef signed char Sint8;
typedef char Char8;
typedef int Sint32;
typedef unsigned int Uint32;
typedef unsigned long long Uint64;

typedef struct {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} SrdRMode;

/* The CRI sector-read object (cri_srd.c), 0x38 bytes. */
typedef struct SRD_OBJ {
    Sint8 used;                 /* 0x00 */
    Sint8 devtype;              /* 0x01 */
    Sint8 stat;                 /* 0x02 */
    Char8 rsv;                  /* 0x03 */
    Sint32 break_flg;           /* 0x04 */
    Uint32 d_lsn;               /* 0x08 */
    Uint32 d_sct;               /* 0x0C */
    void *d_buf;                /* 0x10 */
    SrdRMode d_mode;            /* 0x14 */
    void *h_buf;                /* 0x18 */
    Uint64 h_byte;              /* 0x20 */
    Uint64 h_skpos;             /* 0x28 */
    int h_fd;                   /* 0x30 */
    int err_code;               /* 0x34 */
} SRD_OBJ, *SRD;

#define SRD_STAT_STOP   0

extern SRD_OBJ D_003D8410;      /* srd_obj, the only object */
extern volatile Sint32 D_003D8470;   /* srd_create_cnt; volatile keeps the lui+addiu address and the slot order retail has */

extern void Forward33B568_33B688(void);  /* SVM_Lock */
extern int Forward33B5C8_33B6B8(void);  /* SVM_Unlock */


/* Takes the one sector-read object if it is free; NULL when it is in use. */
__attribute__((section(".text.SRD_Create")))
SRD SRD_Create(void)
{
    SRD srd;
    SRD srdhn;

    srdhn = 0;
    Forward33B568_33B688();
    srd = &D_003D8410;
    if (srd->used == 0) {
        srd_reset_obj();
        srd->used = 1;
        srd->rsv = -1;
        srd->stat = SRD_STAT_STOP;
        D_003D8470++;
        srd->break_flg = 0;
        srdhn = srd;
    }
    Forward33B5C8_33B6B8();
    return srdhn;
}

/* cygnus-2.96, -freorder-blocks dropped. hn points at a handle whose first word is its id. */
#define MWSFSVR_ON  1               /* D_003EC7DC: the server runs */

extern int D_003EC7DC;              /* server state, also the id a live handle carries */
extern char D_00459378[];           /* error text for a null handle */

extern int func_00349720(int *hn);       /* the handle's word at 0x60 */



/* The id read through a volatile pointer: reorg then leaves the bnez slot empty, as retail does. */
static __inline__ int HandleId(volatile int *hn)
{
    return *hn;
}

/* With the server running, hands a live handle to mwsfd_ExecSvrHndl unless one
 * of the two server owners already holds its id. Returns 0 otherwise. */
__attribute__((section(".text.mwSfdExecSvrHndl")))
int mwSfdExecSvrHndl(int *hn)
{
    int on = D_003EC7DC;
    int id;

    if (on != MWSFSVR_ON)
        return 0;
    if (hn == 0) {
        MWSFSVM_Error(D_00459378);
        return 0;
    }
    id = HandleId(hn);
    if (id != on)
        return 0;
    if (func_00349720(hn) == id)
        return 0;
    if (MWSFD_GetReqSvrBdrLib() == id) {
        return 0;
    }
    return mwsfd_ExecSvrHndl(hn);
}
