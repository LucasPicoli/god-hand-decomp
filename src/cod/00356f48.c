/* cygnus-2.96 matched TU. */

/* cygnus-2.96, -freorder-blocks dropped; cloned from SFD_SetTotTime. */
extern int Obj34D8_SetGlobalEE0B8_IfField48(void *obj);

extern int SFPL2_Pause(char *hn, unsigned int mode);

/* The part of the Sofdec handle the pause call reads. Names are ours. */
typedef struct SfdPauseHn {
    char unk00[0x44];
    int pauseSet;               /* 0x44 1 once a pause request was sent */
    char unk48[8];
    int pauseSw;                /* 0x50 the last pause switch, 0 for none */
} SfdPauseHn;

#define SFD_ERR_PAUSE   0xFF000142  /* error code reported while the global is active */

#define SFPL2_RESUME    0           /* SFPL2_Pause modes */
#define SFPL2_PAUSE     1
#define SFPL2_REPAUSE   2

/* Pause (sw != 0) or resume (sw == 0) playback: report an error while the
 * global is active; a first pause sends mode 1, a pause on a pause mode 2, a
 * resume mode 0 (nothing to do when not paused). Returns SFPL2_Pause's result. */
__attribute__((section(".text.SFD_Pause")))
int SFD_Pause(SfdPauseHn *hn, int sw)
{
    unsigned int mode;
    unsigned int repause;
    int ret;

    ret = Obj34D8_SetGlobalEE0B8_IfField48(hn);
    if (ret != 0) {
        return func_0034DD70(0, SFD_ERR_PAUSE);
    }
    /* The 2 in its own local: as a literal, the mode-1 load is scheduled
     * ahead of the error-code ori and reorg puts the ori in the beqz slot. */
    repause = SFPL2_REPAUSE;
    mode = SFPL2_PAUSE;
    if (hn->pauseSw) mode = repause;
    if (sw == 0) {
        if (hn->pauseSw == 0) {
            return 0;
        }
        mode = SFPL2_RESUME;
    }
    hn->pauseSw = sw;
    ret = SFPL2_Pause((char *)hn, mode);
    hn->pauseSet = 1;
    return ret;
}
