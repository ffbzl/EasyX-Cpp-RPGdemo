#include "PicManagerClass.h"
#include "drawFuncs.h"
#include "ResClass.h"
#include "BuffClass.h"


//void PicManagerClass:

void PicManagerClass::emplacePlayerPic(std::string img, LPCTSTR path, LPCTSTR pathM)
{
	
	int Wid = relX( RSIZEX );
	int Hei = relY( RSIZEY );
	
	playerPics[img]; 
    loadimage(&playerPics[img], path, Wid, Hei); 
    
    playerMaskPics[img]; 
    loadimage(&playerMaskPics[img], pathM, Wid, Hei);
	

	
}

void PicManagerClass::emplaceDecoPic(std::string img, LPCTSTR path, LPCTSTR pathM)
{
	int Wid = relX( RSIZEX );
	int Hei = relY( RSIZEY );
	
	decoPics[img]; 
    loadimage(&decoPics[img], path, Wid, Hei); 
    
    decoMaskPics[img]; 
    loadimage(&decoMaskPics[img], pathM, Wid, Hei);
}

void PicManagerClass::emplaceEnemyPic(std::string img, LPCTSTR path, LPCTSTR pathM)
{
	int Wid = relX( 0.15 );
	int Hei = relX( 0.15 );
	
	enemyPics[img]; 
    loadimage(&enemyPics[img], path, Wid, Hei); 
    
    enemyMaskPics[img]; 
    loadimage(&enemyMaskPics[img], pathM, Wid, Hei);
}

void PicManagerClass::emplaceMenuPic(std::string img, LPCTSTR path,  LPCTSTR pathM, float rx=RSIZEX, float ry=RSIZEY)
{
	
	int Wid = relX( rx );
	int Hei = relY( ry );
	
	menuPics[img]; 
    loadimage(&menuPics[img], path, Wid, Hei); 
    
    menuMaskPics[img]; 
    loadimage(&menuMaskPics[img], pathM, Wid, Hei);
	
}


void PicManagerClass::emplaceTilePic(std::string img, LPCTSTR path)
{
	int Wid = relX( RSIZEX );
	int Hei = relY( RSIZEY );
	
	tilePics[img]; 
    loadimage(&tilePics[img], path, Wid, Hei); 
}

void PicManagerClass::emplaceBuffPic(std::string img, LPCTSTR path)
{
	int Wid = relX( 0.04 );
	int Hei = Wid;
	
	buffPics[img]; 
    loadimage(&buffPics[img], path, Wid, Hei); 
}

void PicManagerClass::imgInit()
{	
	imgResize();
	
	emplacePlayerPic("PlayerFront","pics/PlayerFront.png", "pics/PlayerFrontMask.png");
	emplacePlayerPic("PlayerBack","pics/PlayerBack.png", "pics/PlayerBackMask.png");
	emplacePlayerPic("PlayerLeft","pics/PlayerLeft.png", "pics/PlayerLeftMask.png");
	emplacePlayerPic("PlayerRight","pics/PlayerRight.png", "pics/PlayerRightMask.png");
	emplacePlayerPic("PR01","pics/PR01.png","pics/PR01M.png");
	emplacePlayerPic("PL01","pics/PL01.png","pics/PL01M.png");
	emplacePlayerPic("PB01","pics/PB01.png","pics/PB01M.png");
	emplacePlayerPic("PB02","pics/PB02.png","pics/PB02M.png");
	emplacePlayerPic("PF01","pics/PF01.png","pics/PF01M.png");
	emplacePlayerPic("PF02","pics/PF02.png","pics/PF02M.png");
	
	
	emplaceTilePic("Grass","pics/Grass.png");
	emplaceTilePic("FenceH","pics/FenceH.png");
	emplaceTilePic("FenceV","pics/FenceV.png");
	emplaceTilePic("Teleport","pics/Teleport.png");
	
	emplaceDecoPic("Star","pics/Star.png", "pics/StarMask.png");
	emplaceDecoPic("Chest","pics/Chest.png", "pics/ChestMask.png");
	
	
	menuPicInit();
	buffPicInit();
	enemyPicInit();
} 

//-----Change the following funcs in the meantime
void PicManagerClass::menuPicInit()// 9X*? = 16x * 0.2
{
	emplaceMenuPic("Book","pics/Book.png", "pics/BookMask.png", 0.4, 0.7);
	emplaceMenuPic("Hint","pics/Hint.png", "pics/HintMask.png", 0.2, (0.2*16/9));
	emplaceMenuPic("Dia","pics/Dia.png", "pics/DiaMask.png", 0.7, 0.3);
	
	emplaceMenuPic("MaruF","pics/MaruF.png", "pics/MaruFM.png");
	emplaceMenuPic("MaruB","pics/MaruB.png", "pics/MaruBM.png");
	emplaceMenuPic("MaruL","pics/MaruL.png", "pics/MaruLM.png");
	emplaceMenuPic("MaruR","pics/MaruR.png", "pics/MaruRM.png");
	
	emplaceMenuPic("RaNF","pics/RaNF.png", "pics/RaNFM.png");
	emplaceMenuPic("RaNB","pics/RaNB.png", "pics/RaNBM.png");
	emplaceMenuPic("RaNL","pics/RaNL.png", "pics/RaNLM.png");
	emplaceMenuPic("RaNR","pics/RaNR.png", "pics/RaNRM.png");
	
	emplaceMenuPic("GuideF","pics/GuideF.png", "pics/GuideFM.png");
	emplaceMenuPic("GuideB","pics/GuideB.png", "pics/GuideBM.png");
	emplaceMenuPic("GuideL","pics/GuideL.png", "pics/GuideLM.png");
	emplaceMenuPic("GuideR","pics/GuideR.png", "pics/GuideRM.png");
	
}

void PicManagerClass::menuPicResize()
{
	int Wid = relX( RSIZEX );
	int Hei = relY( RSIZEY );
	for(auto& x:menuPics)
	{
		x.second.Resize(Wid,Hei);
	}
	for(auto& x:menuMaskPics)
	{
		x.second.Resize(Wid,Hei);
	}
	menuPics["Book"].Resize(relX(0.4),relY(0.7));
	menuMaskPics["Book"].Resize(relX(0.4),relY(0.7));
	
	menuPics["Hint"].Resize(relX(0.2), relY( (0.2*16/9) ) );
	menuMaskPics["Hint"].Resize(relX(0.2), relY( (0.2*16/9) ) );
	
	menuPics["Dia"].Resize(relX(0.7),relY(0.3));
	menuMaskPics["Dia"].Resize(relX(0.7),relY(0.3));
	
}
//-----Change the above funcs in the meantime

void PicManagerClass::buffPicInit()
{
	emplaceBuffPic("Bleed","pics/Bleed.png");
	emplaceBuffPic("Bleed2","pics/Bleed2.png");
	emplaceBuffPic("Weaken","pics/Weaken.png");
	emplaceBuffPic("Armor","pics/Armor.png");
	emplaceBuffPic("Strength","pics/Strength.png");
}

void PicManagerClass::buffPicResize()
{
	int Wid = relX( 0.04 );
	int Hei = Wid;
	for(auto& x :buffPics)
	{
		x.second.Resize(Wid,Hei);
	}
}

void PicManagerClass::enemyPicInit()
{
	emplaceEnemyPic("Rabbit","pics/RaNF.png", "pics/RaNFM.png");
	emplaceEnemyPic("Cadet","pics/Cadet.png", "pics/CadetMask.png");
	emplaceEnemyPic("Archer","pics/Archer.png", "pics/ArcherMask.png");
	emplaceEnemyPic("Guard","pics/Guard.png", "pics/GuardMask.png");
}

void PicManagerClass::enemyPicResize()
{
	int Wid = relX( 0.15 );
	int Hei = relX( 0.15 );
	for(auto& x :enemyPics)
	{
		x.second.Resize(Wid,Hei);
	}
	for(auto& x :enemyMaskPics)
	{
		x.second.Resize(Wid,Hei);
	}
}


void PicManagerClass::imgResize()
{
	int Wid = relX( RSIZEX );
	int Hei = relY( RSIZEY );
	
	for(auto& x: playerPics)
	{
		x.second.Resize(Wid,Hei);
	}
	
	for(auto& x: playerMaskPics)
	{
		x.second.Resize(Wid,Hei);
	}
	
	for(auto& x: tilePics)
	{
		x.second.Resize(Wid,Hei);
	}
	
	for(auto& x: decoPics)
	{
		x.second.Resize(Wid,Hei);
	}
	
	for(auto& x: decoMaskPics)
	{
		x.second.Resize(Wid,Hei);
	}
	
	menuPicResize();
	buffPicResize();
	enemyPicResize();
}



imageMap& PicManagerClass::getPlayerPics()
{
	return playerPics;
}

imageMap& PicManagerClass::getPlayerMaskPics()
{
	return playerMaskPics;
}

imageMap& PicManagerClass::getTilePics()
{
	return tilePics;
}

imageMap& PicManagerClass::getDecoPics()
{
	return decoPics;
}

imageMap& PicManagerClass::getDecoMaskPics()
{
	return decoMaskPics;
}
// 0 : GRASS 1 : FENCEH  2 : STAR
IMAGE* PicManagerClass::getImage(int inputInt)
{
	switch(inputInt)
	{
		case 0:
			return &tilePics["Grass"];
		case 1:
			return &tilePics["FenceH"];
		case 2:
			return &decoPics["Star"];
		case 5:
			return &tilePics["Teleport"];
		case 7:
			return &decoPics["Chest"];	
	}
	
	
}

IMAGE* PicManagerClass::getMaskImage(int inputInt)
{
	switch(inputInt)
	{
;
		case 2:
			return &decoMaskPics["Star"];
		case 7:
			return &decoMaskPics["Chest"];
	}
}

IMAGE* PicManagerClass::getMenuImage(std::string inputStr)
{
	return &menuPics[inputStr];
}

IMAGE* PicManagerClass::getMenuMaskImage(std::string inputStr)
{
	return &menuMaskPics[inputStr];
}

IMAGE* PicManagerClass::getBuffPic(int input)
{
	switch(input)
	{
		case WEAKEN10:
		case WEAKEN30:
			return &buffPics["Weaken"];
			break;	
		case BLEED5:	
			return &buffPics["Bleed"];
			break;	
		case BLEED20:
		case BLEED30:
			return &buffPics["Bleed2"];
			break;	
		case ARMOR15:
		case ARMOR30:
			return &buffPics["Armor"];
			break;
		case STRENGTH15:
		case  STRENGTH30:
			return &buffPics["Strength"];
			break;	
			
	}
	
	
}

IMAGE* PicManagerClass::getEnemyPic(std::string inputStr)
{
	return &enemyPics[inputStr];
}

IMAGE* PicManagerClass::getEnemyMaskPic(std::string inputStr)
{
	return &enemyMaskPics[inputStr];
}






