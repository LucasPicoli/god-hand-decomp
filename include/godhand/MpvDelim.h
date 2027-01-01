/* include/godhand/MpvDelim.h - the start codes of an MPEG video stream, as MPV_CheckDelim reports
 * them. */
#ifndef GODHAND_MPVDELIM_H
#define GODHAND_MPVDELIM_H

/* MPV_CheckDelim results: the start code at the pointer. The bits are also combined into masks.
 * That they are an enum is our guess: with int *found, 5 words of sfmpv_BsearchDelim differ
 * (0x351354). */
typedef enum MpvDelim {
    MPV_DLM_NONE       = 0,
    MPV_DLM_SLICE_NEXT = 0x01,  /* slice of a later row */
    MPV_DLM_SLICE_TOP  = 0x02,  /* slice of row 1 only */
    MPV_DLM_SLICE      = 0x03,  /* slice of row 1; a slice of any row tests (r & MPV_DLM_SLICE) */
    MPV_DLM_PSC        = 0x04,  /* picture */
    MPV_DLM_GSC        = 0x08,  /* group of pictures */
    MPV_DLM_ESC        = 0x10,  /* extension */
    MPV_DLM_UDSC       = 0x20,  /* user data */
    MPV_DLM_SHC        = 0x40,  /* sequence header */
    MPV_DLM_SEC        = 0x80   /* sequence end */
} MpvDelim;

#endif /* GODHAND_MPVDELIM_H */
