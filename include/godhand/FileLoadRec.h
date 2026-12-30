/* include/godhand/FileLoadRec.h - one object file load in flight.
 *
 * A load is started with an object id on a cDataSlot (cDataManager.h): it converts
 * the id (func_003078E0), builds the file name (FileNameFromObjId) and asks
 * cDvd_ReadAlloc to read the file into a buffer it allocates.
 */
#ifndef GODHAND_FILELOADREC_H
#define GODHAND_FILELOADREC_H

#define FILELOAD_STATE_READING   1      /* state: the read was started */
#define FILELOAD_FLAG_STARTED    1      /* flags bit 0 */

extern int func_003078E0(unsigned int a);   /* the converted object id, -1 when there is none */

#endif
