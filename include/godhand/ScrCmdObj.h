/* include/godhand/ScrCmdObj.h - script command runner (sn code at 0x2B2638..0x2B3C20).
 *
 * The runner holds a pointer to the current command record at 0x8C. The first
 * halfword of a record is the opcode; its high byte selects the handler.
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_SCRCMDOBJ_H
#define GODHAND_SCRCMDOBJ_H

#define SCRCMD_OP_MASK 0xFF00

typedef struct ScrCmdObj {
    char unk00[0x8C];
    unsigned short *rec;                /* 0x8C current command record */
} ScrCmdObj;

#endif /* GODHAND_SCRCMDOBJ_H */
