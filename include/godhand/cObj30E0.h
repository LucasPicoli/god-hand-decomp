/* include/godhand/cObj30E0.h - the 0x30E0-byte object built at 0x317D50 and
 * 0x3181A8 (sn code). Derives from cObjBase (0x000..0x4CF, method table at
 * 0x214); holds an array of 44 0xA0-byte records at 0x13A0 whose vectors the
 * constructor zeroes, eight vectors in a 4 x 2 grid at 0x3000, and loose
 * vectors and flags between them. Factory ids 0x600 (0x317D50) and the
 * default arm of the 0x312B00 factory (0x3181A8). Field names are ours;
 * offsets are exact.
 */
#ifndef GODHAND_COBJ30E0_H
#define GODHAND_COBJ30E0_H

#define COBJ30E0_SIZE       0x30E0
#define COBJ30E0_ALIGN      0x10
#define COBJ30E0_ENT_NUM    44          /* records at 0x13A0 */
#define COBJ30E0_ENT_SIZE   0xA0
#define COBJ30E0_GRID_ROWS  4           /* vector pairs at 0x3000 */
#define COBJ30E0_GRID_COLS  2

typedef struct cObj30E0Ent {
    char unk00[COBJ30E0_ENT_SIZE];      /* vectors at 0x00 0x10 0x30 0x40 0x50 0x80 */
} cObj30E0Ent;

typedef struct cObj30E0Vec {
    float v[4];
} cObj30E0Vec;

typedef struct cObj30E0 {
    char base[0x214];                   /* cObjBase */
    void *vt;                           /* 0x214 */
    char unk218[0x4D0 - 0x218];
    unsigned char flag4D0;              /* 0x4D0 cleared at construction */
    char unk4D1[0x4E0 - 0x4D1];
    unsigned char flag4E0;              /* 0x4E0 cleared at construction */
    char unk4E1[0x1390 - 0x4E1];
    unsigned char flag1390;             /* 0x1390 cleared at construction */
    char unk1391[0x13A0 - 0x1391];
    cObj30E0Ent ent[COBJ30E0_ENT_NUM];  /* 0x13A0 */
    char unk2F20[0x2F80 - 0x2F20];
    cObj30E0Vec vec2F80;                /* 0x2F80 */
    char unk2F90[0x2FA0 - 0x2F90];
    unsigned char flag2FA0;             /* 0x2FA0 cleared at construction */
    char unk2FA1[0x2FB0 - 0x2FA1];
    cObj30E0Vec vec2FB0;                /* 0x2FB0 */
    char unk2FC0[0x2FD0 - 0x2FC0];
    cObj30E0Vec vec2FD0;                /* 0x2FD0 */
    cObj30E0Vec vec2FE0;                /* 0x2FE0 */
    unsigned char flag2FF0;             /* 0x2FF0 cleared at construction */
    char unk2FF1[0x3000 - 0x2FF1];
    cObj30E0Vec grid[COBJ30E0_GRID_ROWS][COBJ30E0_GRID_COLS]; /* 0x3000 */
    char unk3080[0x30A4 - 0x3080];
    int count30A4;                      /* 0x30A4 cleared at construction */
    char unk30A8[0x30C0 - 0x30A8];
    cObj30E0Vec vec30C0;                /* 0x30C0 */
    cObj30E0Vec vec30D0;                /* 0x30D0 */
} cObj30E0;

typedef char cObj30E0_size_check[sizeof(cObj30E0) == COBJ30E0_SIZE ? 1 : -1];

#endif
