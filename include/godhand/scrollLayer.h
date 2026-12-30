/* include/godhand/scrollLayer.h - the 2D scroll layers. */
#ifndef GODHAND_SCROLLLAYER_H
#define GODHAND_SCROLLLAYER_H

/* Indices of five mark layers, copied whole from rodata. */
typedef struct { int w[5]; } MarkTbl;

/* Shows (on != 0) or hides layer id. */
void displayScrollLayer(int id, int on);

/* Hide self's bank layers, then show the layer at 0x400 (sel not 0) or at 0x404. */
void Scroll_showLayerBySelector(char *self, int sel);

#endif
