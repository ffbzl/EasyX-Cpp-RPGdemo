#include <easyx.h>
#include <unordered_map>
#include <cstdlib>
#include "PlayerClass.h"
#include "drawFuncs.h"
#include "keysTrackClass.h"
#include "MapClass.h"
#include "PicManagerClass.h"
#include <iostream>//t

using std::cout;
using std::endl;





PlayerClass::PlayerClass()
{
	refresh();
	
	
	imageMap& playerPics = PicManager.getPlayerPics();
	imageMap& playerMaskPics = PicManager.getPlayerMaskPics();
	
	pic[UP]= &playerPics["PlayerBack"] ;
	picM[UP]= &playerMaskPics["PlayerBack"] ;
	pic[DOWN]= &playerPics["PlayerFront"] ;
	picM[DOWN]= &playerMaskPics["PlayerFront"] ;
	pic[LEFT]= &playerPics["PlayerLeft"] ;
	picM[LEFT]= &playerMaskPics["PlayerLeft"] ;
	pic[RIGHT]= &playerPics["PlayerRight"] ;
	picM[RIGHT]= &playerMaskPics["PlayerRight"] ;
	
	AnimationInit();	
}

void PlayerClass::AnimationInit()//i hate this
{
	ani.reserve(4);
	for(int i=4; i; i--)
	{
		ani.push_back(AnimationClass(0,0));
	}
	int gapTime = 300;
	
	AnimationClass forUp(3,gapTime);
	AnimationClass forDown(3,gapTime);
	AnimationClass forLeft(2,gapTime);
	AnimationClass forRight(2,gapTime);
	
	std::vector< IMAGE* >& UpP = forUp.getPics();
	std::vector< IMAGE* >& UpPM = forUp.getPicsM();
	
	std::vector< IMAGE* >& DownP = forDown.getPics();
	std::vector< IMAGE* >& DownPM = forDown.getPicsM();
	
	std::vector< IMAGE* >& LeftP = forLeft.getPics();
	std::vector< IMAGE* >& LeftPM = forLeft.getPicsM();
	
	std::vector< IMAGE* >& RightP = forRight.getPics();
	std::vector< IMAGE* >& RightPM = forRight.getPicsM();
	
	imageMap& pPics = PicManager.getPlayerPics();
	imageMap& pMPics = PicManager.getPlayerMaskPics();
	
	UpP[0] = &pPics["PlayerBack"];
	UpP[1] = &pPics["PB01"];
	UpP[2] = &pPics["PB02"];	
	UpPM[0] = &pMPics["PlayerBack"];
	UpPM[1] = &pMPics["PB01"];
	UpPM[2] = &pMPics["PB02"];
	
	DownP[0] = &pPics["PlayerFront"];
	DownP[1] = &pPics["PF01"];
	DownP[2] = &pPics["PF02"];
	DownPM[0] = &pMPics["PlayerFront"];
	DownPM[1] = &pMPics["PF01"];
	DownPM[2] = &pMPics["PF02"];
	
	LeftP[0] = &pPics["PlayerLeft"];
	LeftP[1] = &pPics["PL01"];
	LeftPM[0] = &pMPics["PlayerLeft"];
	LeftPM[1] = &pMPics["PL01"];
	
	RightP[0] = &pPics["PlayerRight"];
	RightP[1] = &pPics["PR01"];
	RightPM[0] = &pMPics["PlayerRight"];
	RightPM[1] = &pMPics["PR01"];
		
	ani[UP]=forUp;
	ani[DOWN]=forDown;
	ani[LEFT]=forLeft;
	ani[RIGHT]=forRight;
}

void PlayerClass::belongingsInit()
{
	belongings=playerSkillsInit();
}

void PlayerClass::refresh()
{
	
	rspeed = RSIZEX;
	rsizeX = RSIZEX; 
	rsizeY = RSIZEY;
	sizeX=relX(rsizeX);
	sizeY=relY(rsizeY);
	
	speed=relX(rspeed);	
	
	
}



void PlayerClass::draw()
{			
	if(aniNow==-1)
	{
		drawTransIMG(x, y, pic[picNow], picM[picNow]);	
	}else
	{
		ani[aniNow].draw(x,y);
	}
	
}

//u64 IS unsigned long long; defined in PlayerClass.h



void PlayerClass::move()
{
	int direction = KeysChart.getDirection();
	if(direction==STOP)
	{
		aniNow=-1;
		return;
	}
	changePic(direction);
			
	
	u64 timeNow = GetTickCount();
	u64 diff = timeNow - lastMove;
	int maxDiff=50;
	if(diff>maxDiff)
	{
		diff=maxDiff;
	}
		
	lastMove=timeNow;
	
	int Tspeed=speed;
	 if(KeysChart.doWeRun())
	{
		Tspeed*=1.5;
	}
	
	float shortenTimes=0.005;	
	int step=  Tspeed * speedTimes * diff * shortenTimes ;
	
	switch(direction)
	{
			
		case LEFT:					
		case RIGHT:						
		case UP:		
		case DOWN:			
			move(direction,step);
			return;			
	}
	
	static const float sqrt2_2 = 0.7071067811865476f;//考虑优化为查表，但目前没必要 
	step*=sqrt2_2;
	switch(direction)
	{
		case L_U:
			move(LEFT,step);
			move(UP,step);
			break;
			
		case L_D:
			move(LEFT,step);
			move(DOWN,step);
			break;
			
		case R_U:
			move(RIGHT,step);
			move(UP,step);
			break;
			
		case R_D:
			move(RIGHT,step);
			move(DOWN,step);
			break;	
					
	}
	
	
}

void PlayerClass::move(int direction, int step)
{
	if( mapNow->shallWeStop(direction) )
	{ return; }	
	mapNow->isAtEdge();
	if( !(mapNow->edgeAny) )
	{
		moveMap(direction,step);
		return;
	}
	
	if( mapNow->shallWeMoveMap(direction) )
	{		//true:moveMap, false:movePlayer
		moveMap(direction,step);
	}else
	{
		movePlayer(direction,step);
	}
	
	mapNow->doWeTele(direction);
	
}



void PlayerClass::movePlayer(int direction, int step)
{
	switch(direction)
	{
			
		case LEFT:
			x-=step;
			break;
			
		case RIGHT:
			x+=step;
			break;
			
		case UP:
			y-=step;
			break;
			
		case DOWN:
			y+=step;
			break;
						
	}
		

	
}

void PlayerClass::moveMap(int direction, int step)
{
	int& nowX = mapNow->nowX;
	int& nowY = mapNow->nowY;
	
	switch(direction)
	{
			
		case LEFT:
			nowX+=step;
			break;
			
		case RIGHT:
			nowX-=step;
			break;
			
		case UP:
			nowY+=step;
			break;
			
		case DOWN:
			nowY-=step;
			break;
						
	}
	
}

void PlayerClass::changePic(int direction)
{
	int act;
	switch(direction)
	{
			
		case LEFT:
			act=LEFT;
			break;
			
		case RIGHT:
			act=RIGHT;
			break;
			
		case UP:
			act=UP;
			break;
			
		case DOWN:
			act=DOWN;
			break;
						
	}
	switch(direction)
	{
		case L_U:
			act=UP;
			break;
			
		case L_D:
			act=DOWN;
			break;
			
		case R_U:
			act=UP;
			break;
			
		case R_D:
			act=DOWN;
			break;	
					
	}
	picNow=act;
	
	if(act==aniNow)
	{
		return;
	}else
	{
		aniNow=act;
		ani[act].activate();
	}
	
}

void PlayerClass::enterMap(int resX,int resY,MapClass* mapTarget, int mapcode)
{
	mapNow=mapTarget;
	mapCode=mapcode;
	
	x=ResPara.getWid()/2-sizeX/2;
	y=ResPara.getHei()/2-sizeY/2;
	
	sizeX=mapNow->sizeX;
	sizeY=mapNow->sizeY;
	
	int &nowX = mapNow->nowX;
	int &nowY = mapNow->nowY;
	
	nowX=(-1)*sizeX*(resX-8.5);
	nowY=(-1)*sizeY*(resY-5);
	
	int endX=nowX+ sizeX * (mapNow->mapWid);
	int endY=nowY+ sizeY * (mapNow->mapHei);
	if(endX<relX(1))
	{
		nowX+=relX(1)-endX;
		x+=relX(1)-endX;
	}
	
	if(endY<relY(1))
	{
		nowY+=relY(1)-endY;
		y+=relY(1)-endY;
	}
	
	if(nowX>0)
	{
		x=sizeX;
		nowX=0;		
	}
	
	if(nowY>0)
	{
		y=sizeY; 
		nowY=0;
	}
	
}

std::function<void()> PlayerClass::interact()
{	
	return mapNow->whatWeTrigger();
}



//
//switch(direction)
//	{
//			
//		case LEFT:
//			
//			break;
//			
//		case RIGHT:
//			
//			break;
//			
//		case UP:
//			
//			break;
//			
//		case DOWN:
//			
//			break;
//						
//	}





















