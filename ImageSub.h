#include <easyx.h>

#ifndef IMAGESUB_H
#define IMAGESUB_H

extern IMAGE PlayerFront,PlayerFrontMask;
extern IMAGE PlayerBack,PlayerBackMask;
extern IMAGE PlayerLeft,PlayerLeftMask;
extern IMAGE PlayerRight,PlayerRightMask;

extern IMAGE Grass,FenceH,FenceV;

extern IMAGE Star,StarMask;

extern IMAGE* TilesChart[20];
extern IMAGE* DecoChart[20];
extern IMAGE* DecoMaskChart[20];

void imageResize();
void imagesInit();

#endif
