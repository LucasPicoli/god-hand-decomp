/* include/godhand/seqTrack.h - a sound track (sn code at 0x377AC0).
 *
 * A track owns three halfword tables at 0x60, 0x68 and 0x70. The copy routine walks the node pool
 * D_0076CF20 (seqNode.h) and, for each live kind-2 node owned by the track, loads one entry of each
 * table into the node. Field names are ours; offsets are exact.
 */
#ifndef GODHAND_SEQTRACK_H
#define GODHAND_SEQTRACK_H

#include "godhand/seqNode.h"

#define SEQNODE_NUM      48
#define SEQNODE_KIND_LIVE 0x02      /* kind bit: the node is a running sequence */
#define SEQTRACK_PART_A   1         /* part: pairs, entries picked by index / 2 */
#define SEQTRACK_PART_B   2         /* part: one entry by index % 2 */
#define SEQNODE_SUB_A     0x9       /* sub bits set once part A is copied */
#define SEQNODE_SUB_B     0xA       /* sub bits set once part B is copied */

typedef struct SeqTrackTbl {
    char unk00[4];
    int id;                             /* 0x04 */
    char unk08[0x58];
    unsigned short tblA[4];             /* 0x60 */
    unsigned short tblB[4];             /* 0x68 */
    unsigned short tblC[4];             /* 0x70 */
} SeqTrackTbl;

#endif
