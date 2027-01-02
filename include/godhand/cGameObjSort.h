/* include/godhand/cGameObjSort.h - the two halves of the STL sort over cGameObjSortEnt.
 *
 * std::sort calls the introsort loop and then the final insertion sort (0x2A7E9C, 0x2A7EAC).
 * The names are ours.
 */
#ifndef GODHAND_CGAMEOBJSORT_H
#define GODHAND_CGAMEOBJSORT_H

#include "godhand/cGameObj.h"

/* STL __introsort_loop: partition [first, last) down to runs of GAMEOBJ_SORT_THRESHOLD entries; at
 * depth 0 the rest is heap-sorted. dummy and comp are not read (001212d0.c). */
void func_002A8EF0(cGameObjSortEnt *first, cGameObjSortEnt *last, cGameObjSortEnt *dummy, int depth,
                   void *comp);
/* STL __final_insertion_sort (002a8a08.c). */
void cGameObjSortEnt_finalInsertionSort(cGameObjSortEnt *first, cGameObjSortEnt *last, void *tag);

#endif /* GODHAND_CGAMEOBJSORT_H */
