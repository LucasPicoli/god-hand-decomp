/* include/godhand/seqTrack.h - copying a channel's volumes and pans (sn code at 0x377AC0).
 *
 * A channel (SndCh) has three halfword tables, tblA, tblB and tblC. The copy routine walks the
 * node pool D_0076CF20 (seqNode.h) and, for each live kind-2 node owned by the channel, loads one
 * entry of each table into the node. Field names are ours; offsets are exact.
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

#endif
