/* include/godhand/cMovie.h - the movie player front end.
 *
 * cMovie drives the full motion video. The movie object holds a pointer to
 * a table of MOVIE_TRACK_NUM tracks (0xAC bytes each) and, per track, the
 * handle cMovie_Start gave the clip playing on it. Starting a movie
 * takes a free track, picks the clip description (D_005E7BF0, or D_005E7D10
 * when D_00747A0C is set), queues it, and sets the "movie playing" bit
 * (0x2000) in the system state word D_00747A84. Stopping clears that bit.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CMOVIE_H
#define GODHAND_CMOVIE_H

#define MOVIE_TRACK_NUM    3
#define MOVIE_SYS_PLAYING  0x2000       /* bit of D_00747A84 */

/* cMovieTrack.flags bits read by the player setup (func_002D3D88). The sign
 * bit asks for the effect buffer at 0xA8; it is tested as flags < 0. */
#define MOVIE_TRACK_STREAM  0x01        /* allocate the two stream buffers */
#define MOVIE_TRACK_IMAGE   0x08        /* allocate a plain output image */
#define MOVIE_TRACK_LUMI    0x10        /* luminance effect argument */
#define MOVIE_TRACK_TEXIMG  0x40        /* output image with a texture header */

/* One movie track: the stream player handle, the heap buffers it owns, the
 * player setup and the effect buffer. ResHolder_release frees and resets it. */
typedef struct cMovieTrack {
    int handle;                         /* 0x00 stream player, 0 while the track is free */
    void *buf04;                        /* 0x04 heap buffer */
    void *work;                         /* 0x08 decoder work */
    void *stm[2];                       /* 0x0C stream buffers */
    void *img;                          /* 0x14 output image */
    int cell18;                         /* 0x18 */
    short w;                            /* 0x1C picture size */
    short h;                            /* 0x1E */
    char unk20[8];
    int f28;                            /* 0x28 0x31 enables the luminance effect */
    int f2C;                            /* 0x2C */
    int f30;                            /* 0x30 1 also needs an output image */
    int f34;                            /* 0x34 */
    int f38;                            /* 0x38 */
    int flags;                          /* 0x3C MOVIE_TRACK_* bits */
    short lumi0;                        /* 0x40 luminance parameters, 31 and 100 after a release */
    short lumi1;                        /* 0x42 */
    char unk44[0x14];
    int id58;                           /* 0x58 */
    int id5C;                           /* 0x5C */
    int unk60;                          /* 0x60 func_002D42E0 sets it to 1 */
    char unk64[0x40];
    int status;                         /* 0xA4 the last mwPlyGetStat result */
    void *fxbuf;                        /* 0xA8 effect buffer, only when flags < 0 */
} cMovieTrack;                          /* 0xAC */

extern cMovieTrack D_005E7E30[MOVIE_TRACK_NUM]; /* the track table MoviePool_init installs */

extern void ResHolder_release(cMovieTrack *track);
/* If the track holds a player, release it (Forward345EE0_345EC8), then ResHolder_release. */
void FreeResourceNode_2D3710(cMovieTrack *track);
/* If the track holds a player, set unk60 to 1. */
void func_002D42E0(cMovieTrack *track);
/* The player's mwPlyGetStat status, also kept in status; 0 when the track holds no player. */
int func_002D4210(cMovieTrack *track);
void cMovieTrack_stop(cMovieTrack *track);

/* 1 while the track holds a player. The unsigned char result is what makes
 * the compiler build the 0/1 with a branch, as retail does. */
static __inline__ unsigned char cMovieTrack_inUse(cMovieTrack *t) {
    if (t->handle != 0) return 1;
    return 0;
}

#define MOVIE_ALLOC_NUM  64

/* One block the movie library allocated through func_002B48A0, freed through func_002B48C8. */
typedef struct cMovieAlloc {
    void *mem;                          /* 0x00 0 while the slot is free */
    int heap;                           /* 0x04 the heap it came from */
} cMovieAlloc;                          /* 0x08 */

/* The movie manager, D_005E79D0. func_002B48F0 builds it; MoviePool_init sets it up. */
typedef struct cMovie {
    cMovieTrack *track;                 /* 0x00 MOVIE_TRACK_NUM entries */
    int player[MOVIE_TRACK_NUM];        /* 0x04 handle of the clip on each track, 0 when none */
    int count;                          /* 0x10 the last handle func_002B4F78 gave out */
    unsigned char unk14;                /* 0x14 */
    char pad15[3];
    unsigned int busyMask;              /* 0x18 bit n set while track n plays a flagged clip */
    cMovieAlloc alloc[MOVIE_ALLOC_NUM]; /* 0x1C */
} cMovie;                               /* 0x21C */

extern cMovie D_005E79D0;

/* The movie calls: cMovie_Start returns a clip handle, and the next three find the track
 * playing that handle (func_002B4F98) and act on it. With no such track, cMovie_haltActive
 * does nothing, cMovie_GetStatus returns 0 and cMovie_Stop still clears the playing bit. */
/* Retail: Start__6cMovieib. arg, a bool, is not read. */
extern int cMovie_Start(cMovie *self, int id, int arg);
extern void cMovie_haltActive(cMovie *self, unsigned int handle);
/* Retail: GetStatus__6cMovieUi. */
extern int cMovie_GetStatus(cMovie *self, unsigned int handle);
/* Retail: Stop__6cMovieUi. */
extern void cMovie_Stop(cMovie *self, unsigned int handle);
/* The track playing handle, or 0 when handle is 0 or no track plays it. */
cMovieTrack *func_002B4F98(cMovie *self, unsigned int handle);
void cMovie_stopAllTracks(cMovie *self);
int cMovie_isIdle(cMovie *self);
void MoviePool_init(cMovie *self);
/* Finish the movie library's effect pass (mwPlyFinishSfdFx). self is not read. */
void func_002B4A30(cMovie *self);

/* Set to 1 when a movie starts (sw at 0x2B4CFC); the vblank handler, func_0030B148, reads and
 * clears it, so it is volatile. */
extern volatile int D_003C3CD4;

/* One clip description in the tables D_005E7BF0 (normal) and D_005E7D10
 * (when D_00747A0C is set), 0x30 bytes each. */
#define MOVIE_CLIP_LOCK_PAD  0x20       /* flags: hold the pad while the clip plays */

typedef struct cMovieClip {
    const char *name;                   /* 0x00 cMovieTrack_start copies it into the track */
    char unk04[0x28];
    unsigned int flags;                 /* 0x2C */
} cMovieClip;                           /* 0x30 */

extern cMovieClip D_005E7BF0[];
extern cMovieClip D_005E7D10[];

/* Copy one 16x16 block of 32-bit pixels from src to dst, in an image width pixels wide. */
void func_002D4C20(cMovieTrack *track, int dst, int src, int width);
/* Wait for the DMA channel chosen in D_PCR; track is not read. */
void func_002D4DA0(cMovieTrack *track);

/* The first free track (handle 0), or -1 when all MOVIE_TRACK_NUM play. */
int func_002B4F38(cMovie *self);
/* The next movie handle from count (0x10), skipping 0. */
int func_002B4F78(cMovie *self);
/* Start the clip (its name is the first word) on track; 1 on success. */
int cMovieTrack_start(cMovieTrack *track, const char **clip);

typedef char cMovieTrack_size_check[(sizeof(cMovieTrack) == 0xAC) ? 1 : -1];
typedef char cMovie_size_check[(sizeof(cMovie) == 0x21C) ? 1 : -1];

#endif
