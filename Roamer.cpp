#include "Roamer.h"
#include "MapClass.h"
#include "RandomerClass.h"
#include "drawFuncs.h"
#include "PicManagerClass.h"
#include "StateMach.h"
#include "EnemySet.h"
#include "MapClass.h"
#include "PlayerClass.h"
#include "ItemManagerClass.h"
#include <iostream>
using std::cout;
using std::endl;

Roamer finalFightControl;

void Roamer::changePic()
{
	picNow=direction;
}

void Roamer::getDirection()
{
	direction=Randomer.getRandom(UP,RIGHT);
	changePic();
	distanceLeft=relX(RSIZEX)*2;
}

void Roamer::turnAway()
{
	switch(direction)
	{
		case UP:
			direction=DOWN;
			break;
		case DOWN:
			direction=UP;
			break;
		case LEFT:
			direction=RIGHT;
			break;
		case RIGHT:
			direction=LEFT;
			break;			
	}
	changePic();
	distanceLeft=relX(RSIZEX)*2;
}

void Roamer::move()
{					
	u64 timeNow = GetTickCount();
	u64 diff = timeNow - lastMove;
	int maxDiff=50;
	if(diff>maxDiff)
	{
		diff=maxDiff;
	}
		
	lastMove=timeNow;
	
	int speed=relX(rspeed)/4;
	
	float shortenTimes=0.005;	
	int step= speed * diff * shortenTimes ;
	
	move(step);	
		
}

void Roamer::move(int step)
{
	
	if(step>distanceLeft)
	{
		step=distanceLeft;
		distanceLeft=0;
	}else
	{
		distanceLeft-=step;
	}
	
	tryMove(step);
	
	

	if(distanceLeft==0)
	{
		getDirection();
	}		
}

void Roamer::tryMove(int step)
{
	if( shallWeStop() )
	{ 
		turnAway(); 
	}	
	
	switch(direction)
	{
		case UP:
			y-=step;
			break;
		case DOWN:
			y+=step;
			break;
		case LEFT:
			x-=step;
			break;
		case RIGHT:
			x+=step;
			break;			
	}

}

bool Roamer::shallWeStop()
{
	int sizeX=map->sizeX;
	int sizeY=map->sizeY;
	
	int startX,endX;
	int startY,endY;
	
	int nowX=map->nowX;
	int nowY=map->nowY;
	
	int endx=x+map->sizeX;
	int endy=y+map->sizeY;
	
	int maxDiff = relX(0.01);
	
	for(auto& sub:map->wall)
	{
		if( sub.i<map->beginI-2||sub.i>map->endI+2||sub.j<map->beginJ-2||sub.j>map->endJ+2 )
		{ continue; }				
		startX= map->nowX + map->sizeX*(sub.j);
		endX=startX+map->sizeX;
		startY= map->nowY + map->sizeY*(sub.i);
		endY=startY+map->sizeY;
		int diff;		
		
		switch(direction)
		{
			
			case LEFT:
				diff = abs( x-endX );
				if( diff<maxDiff && y<endY && y>startY-sizeY )
				{
				
					return true;
				}
				break;
				
			case RIGHT:
				diff = abs( endx-startX );
				if( diff<maxDiff && y<endY && y>startY-sizeY )
				{
				
					return true;
				}
				break;
				
			case UP:
				diff = abs( y-endY );
				if( diff<maxDiff && x>startX-sizeX && x<endX )
				{
				
					return true;
				}
				break;
				
			case DOWN:
				diff = abs( endy-startY );
				if( diff<maxDiff && x>startX-sizeX && x<endX )
				{
				
					return true;
				}
				break;	
						
		}
										
	} 

	return false;
}

void Roamer::draw()
{
	if(!isAlive)
	{
		return;
	}
	int tx=map->nowX+x;
	int ty=map->nowY+y;
	drawTransIMG(tx, ty, pic[picNow], picM[picNow]);	
}

bool Roamer::check()
{
	if(!isAlive)
	{
		return false;
	}
	u64 timeNow=GetTickCount();
	if(timeNow-lastTrigger<2000)
	{
		return false;
	}
	int tX=map->nowX+x;
	int tY=map->nowY+y;
	int tXEnd=tX+relX(RSIZEX);
	int tYEnd=tY+relY(RSIZEY);
	
	int pX=Player.x;
	int pY=Player.y;
	int pXEnd=Player.x+relX(RSIZEX);
	int pYEnd=Player.y+relY(RSIZEY);
	if(tXEnd<=pX||tX>=pXEnd||tY>=pYEnd||tYEnd<=pY)
	{
		
	}else
	{
		FightMenu.showUp(this);
		toFight();
		return true;
	}
	return false;
}

void Roamer::respawn()
{
	int nowX=map->nowX;
	int nowY=map->nowY;
	
	x=nowX+col*map->sizeX;
	y=nowY+row*map->sizeY;
}

void Roamer::respawn(int Row, int Col)
{
	row=Row;
	col=Col;
	int nowX=map->nowX;
	int nowY=map->nowY;
	
	x=nowX+col*map->sizeX;
	y=nowY+row*map->sizeY;
}

void Roamer::lose()
{
	lastTrigger=GetTickCount();
}

void Roamer::getBonus()
{
	bonus();
}

Roamer getNormalRabbit(MapClass* map, int row, int col)
{
	Roamer ret;
	ret.map=map;
	ret.pic[DOWN]= PicManager.getMenuImage("RaNF");
	ret.picM[DOWN]= PicManager.getMenuMaskImage("RaNF");
	ret.pic[UP]= PicManager.getMenuImage("RaNB");
	ret.picM[UP]= PicManager.getMenuMaskImage("RaNB");
	ret.pic[LEFT]= PicManager.getMenuImage("RaNL");
	ret.picM[LEFT]= PicManager.getMenuMaskImage("RaNL");
	ret.pic[RIGHT]= PicManager.getMenuImage("RaNR");
	ret.picM[RIGHT]= PicManager.getMenuMaskImage("RaNR");
	
	ret.toFight=[]
	{
		stater.change(FIGHTMENU);
		EnemySets.NRabbitFight();
	};
	ret.bonus=[]
	{
		ItemManager.give(ItemManager.getItem("RabbitMeat"),Randomer.getRandom(1,3));
	};
	
	ret.respawn(row,col);
	
	return ret;
}

void finalControlInit()
{
	finalFightControl.bonus=[]
	{
		static int stage=0;
		if(stage==2)
		{
			endGameWin();
		}else
		if(stage==0)
		{
			FightMenu.showUp(&finalFightControl);			
			FightMenu.say("还剩六人.");
			EnemySets.finalFight2();
			stage=1;
		}else
		if(stage==1)
		{
			FightMenu.showUp(&finalFightControl);			
			FightMenu.say("还剩三人.还不能倒下.");
			EnemySets.finalFight3();
			stage=2;
		}
		
	};
}

















