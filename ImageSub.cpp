#include <easyx.h>
#include <iostream>//t
#include "drawFuncs.h"
#include "ResClass.h"

IMAGE PlayerFront,PlayerFrontMask;
IMAGE PlayerBack,PlayerBackMask;
IMAGE PlayerLeft,PlayerLeftMask;
IMAGE PlayerRight,PlayerRightMask;

IMAGE Grass,FenceH,FenceV;

IMAGE Star,StarMask;


IMAGE* TilesChart[20] =
{     						//for this magic number: 
		&Grass,					//it's just a big number preventing overflow, don't mind it.
		&FenceV,
		&FenceH,
		
};

IMAGE* DecoChart[20] =
{     	 
		&Star,						
	
};

IMAGE* DecoMaskChart[20] =	// I hate mask images, damn win32api, gimme 32b png...
{
		&StarMask,
		
};


void imageResize()
{
	int Wid = relX( RSIZEX );
	int Hei = relY( RSIZEY );
	
	PlayerFront.Resize(Wid,Hei);
	PlayerFrontMask.Resize(Wid,Hei);
	PlayerBack.Resize(Wid,Hei);
	PlayerBackMask.Resize(Wid,Hei);
	PlayerLeft.Resize(Wid,Hei);
	PlayerLeftMask.Resize(Wid,Hei);
	PlayerRight.Resize(Wid,Hei);
	PlayerRightMask.Resize(Wid,Hei);
	
	Grass.Resize(Wid,Hei);
	FenceV.Resize(Wid,Hei);
	FenceH.Resize(Wid,Hei);
	
	Star.Resize(Wid,Hei);
	StarMask.Resize(Wid,Hei);
	
}

void imagesInit()
{
	int Wid = relX( RSIZEX );
	int Hei = relY( RSIZEY );
	
	imageResize();
	
	loadimage(&PlayerFront,"pics/PlayerFront.png",Wid,Hei);
	loadimage(&PlayerFrontMask,"pics/PlayerFrontMask.png",Wid,Hei);
	loadimage(&PlayerBack , "pics/PlayerBack.png" , Wid,Hei);
	loadimage(&PlayerBackMask , "pics/PlayerBackMask.png" , Wid,Hei);
	loadimage(&PlayerLeft , "pics/PlayerLeft.png" , Wid,Hei);
	loadimage(&PlayerLeftMask , "pics/PlayerLeftMask.png" , Wid,Hei);
	loadimage(&PlayerRight , "pics/PlayerRight.png" , Wid,Hei);
	loadimage(&PlayerRightMask , "pics/PlayerRightMask.png" , Wid,Hei);
	
	loadimage(&Grass , "pics/Grass.png" , Wid,Hei);
	loadimage(&FenceH , "pics/FenceH.png" , Wid,Hei);
	loadimage(&FenceV , "pics/FenceV.png" , Wid,Hei);
	
	loadimage(&Star , "pics/Star.png" , Wid,Hei);
	loadimage(&StarMask , "pics/StarMask.png" , Wid,Hei);
}


//loadimage(& , ".png" , Wid,Hei);







