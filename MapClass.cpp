#include <cstdlib>
#include <vector>
#include "MapClass.h"
#include "drawFuncs.h"
#include "PLayerClass.h" 
#include "ResClass.h"
#include "PairClass.h"
#include "PicManagerClass.h"
#include "KeysTrackClass.h"
#include "ExMenuManagerClass.h"
#include <iostream>//t

using std::cout;
using std::endl;

MapClass::MapClass(
	int hei, 
	int wid,
	float rsizex, 
	float rsizey
	):
	mapHei(hei),
	mapWid(wid),//	
	rsizeX(rsizex),
	rsizeY(rsizey),//
	tiles(hei, std::vector<int>(wid)),
	deco(hei, std::vector<int>(wid))
{
	refresh();
	wall.reserve(wid*hei);
	entities.reserve(wid*hei);
	events.reserve(wid*hei);
}

void MapClass::refresh()
{
	rsizeX=RSIZEX;
	rsizeY=RSIZEY;
	sizeX=relX(rsizeX);
	sizeY=relY(rsizeY);
}


std::vector< std::vector<int> >& MapClass::getTiles()
{
	return tiles;
}

std::vector< std::vector<int> >& MapClass::getDeco()
{
	return deco;
}

std::vector< myPair >& MapClass::getWall()
{
	return wall;
}

std::vector< myPair >& MapClass::getEntities()
{
	return entities;
}

std::vector< myPair >& MapClass::getEvents()
{
	return events;
}

std::set< myPair >& MapClass::getFuncPos()
{
	return funcPos;
}
	
std::map< myPair , std::function<void()> >& MapClass::getFuncs()
{
	return funcs;
}


IMAGE* MapClass::toIMAGET(int tar)
{
	return PicManager.getImage(tar);
}

IMAGE* MapClass::toIMAGED(int tar)
{
	return PicManager.getImage(tar);
}

IMAGE* MapClass::toIMAGEDM(int tar)
{
	return PicManager.getMaskImage(tar);
}



void MapClass::draw()
{
	
	isAtEdge();
	
	beginI= nowY*(-1) /sizeY;
	endI=beginI+9;
	
	beginJ= nowX*(-1) /sizeX;
	endJ=beginJ+16;
	
	
	for(int i=beginI; i<=endI&&i<mapHei; i++)
	{
		for(int j=beginJ; j<=endJ&&j<mapWid; j++)
		{
			int putX = nowX + j * sizeX;
			int putY = nowY + i * sizeY;
			putimage(putX,putY,     toIMAGET(	tiles[i][j])   );
			
		}
	}
	
	for(int i=beginI; i<=endI&&i<mapHei; i++)
	{
		for(int j=beginJ; j<=endJ&&j<mapWid; j++)
		{
			if(deco[i][j]==0){ continue; }
			int putX = nowX + j * sizeX;
			int putY = nowY + i * sizeY;
	
			drawTransIMG(putX,putY, toIMAGED(deco[i][j]) , toIMAGEDM(deco[i][j]));
	
		}
	}
	
	for(auto it=chatters.begin(); it!=chatters.end(); ++it)
	{
		(*it).draw();
	}
	
	roam();
	
}

void MapClass::isAtEdge()
{
	int endX = nowX + mapWid*sizeX;	
	int endY = nowY + mapHei*sizeY;
	
	if(nowX>=0)
	{ 
		edgeStartX=1;
		nowX=0;
	}else
	{
		edgeStartX=0;
	}
	
	if(nowY>=0)
	{ 
		edgeStartY=1;
		nowY=0;
	}else
	{
		edgeStartY=0;
	}
	//-------------------------------
	if( endX <= ResPara.getWid()  )
	{ 
		edgeEndX=1;
		nowX=mapWid*sizeX*(-1) + ResPara.getWid();
	}else
	{
		edgeEndX=0;
	}
	
	if( endY <= ResPara.getHei() )
	{ 
		edgeEndY=1;
		nowY=mapHei*sizeY*(-1) + ResPara.getHei();
	}else
	{
		edgeEndY=0;
	}
	//-------------------------------
	if(edgeStartX||edgeStartY||edgeEndX||edgeEndY)
	{
		edgeAny=1;
	}else
	{
		edgeAny=0;
	}
	
	
}

bool MapClass::shallWeMoveMap(int direction)
{
	int cenX=ResPara.getCenterX();
	int cenY=ResPara.getCenterY();
	
	switch(direction)
	{
			
		case LEFT:
			if(edgeStartX){
				return false;
			}
			if( edgeEndX && ( Player.x > cenX)){
				return false;
			}
			
			break;
			
		case RIGHT:
			if(edgeEndX){
				return false;
			}
			if( edgeStartX && ( Player.x < cenX) ){
				return false;
			}
			break;
			
		case UP:
			if(edgeStartY){
				return false;
			}
			if( edgeEndY && ( Player.y > cenY)){
				return false;
			}
			break;
			
		case DOWN:
			if(edgeEndY){
				return false;
			}
			if( edgeStartY && ( Player.y < cenY)){
				return false;
			}
			break;
						
	}
	
	return true;
}



bool MapClass::shallWeStop(int direction)
{
	
	int startX,endX;
	int startY,endY;
	int& x=Player.x;
	int& y=Player.y;
	int endx=x+sizeX;
	int endy=y+sizeY;
	
	int maxDiff = 7;
	if(KeysChart.doWeRun())
	{
		maxDiff*=2;
	}
	
	for(auto& sub:wall)//二分可优化 
	{
		if( sub.i<beginI||sub.i>endI||sub.j<beginJ||sub.j>endJ )
		{ continue; }
						
		startX= nowX + sizeX*(sub.j);
		endX=startX+sizeX;
		startY= nowY + sizeY*(sub.i);
		endY=startY+sizeY;
		int diff;		
		
		switch(direction)
		{
			
			case LEFT:
				diff = abs( x-endX );
				if( diff<maxDiff && y<endY && y>startY-sizeY )
				{
					x=endX;
					return true;
				}
				break;
				
			case RIGHT:
				diff = abs( endx-startX );
				if( diff<maxDiff && y<endY && y>startY-sizeY )
				{
					x=startX-sizeX;
					return true;
				}
				break;
				
			case UP:
				diff = abs( y-endY );
				if( diff<maxDiff && x>startX-sizeX && x<endX )
				{
					y=endY;
					return true;
				}
				break;
				
			case DOWN:
				diff = abs( endy-startY );
				if( diff<maxDiff && x>startX-sizeX && x<endX )
				{
					y=startY-sizeY;
					return true;
				}
				break;	
						
		}
										
	} 

	return false;
}

myPair MapClass::whereWeTrigger()
{
	int direction = Player.picNow; 
	
	int y = Player.y - nowY;
	int x = Player.x - nowX;
	
	int ti = y / sizeY;
	int tj = x / sizeX;	
	
	if( y%sizeY >= sizeY/2)
	{
		ti++;
	}
	if( x%sizeX >= sizeX/2)
	{
		tj++;
	}
	

	
	switch(direction)
		{
			
			case LEFT:
				tj--;			
				break;
				
			case RIGHT:
				tj++;
				break;
				
			case UP:
				ti--;
				break;
				
			case DOWN:
				ti++;
				break;	
						
		}
			
	return myPair(ti,tj);
}

std::function<void()> MapClass::whatWeTrigger()
{
	myPair target = whereWeTrigger();
	
	auto it = funcPos.find(target);
	if(it==funcPos.end())
	{
		
		auto itTele = telePos.find(target);
		if(itTele==telePos.end())
		{
			
		}else
		{
			activeTele=target;
			KeysChart.resetMove();
			return setLeaveDia;
		}
		
	}else
	{
		Player.aniNow=-1;
		return funcs[target];
	}
	for(auto it = chatters.begin(); it!=chatters.end(); it++)
	{
		if((*it).find(target))
		{
			(*it).active();
			return []{};
		}
	}
	
	return []{};
}

int	MapClass::getTeleTarget()
{
	if(activeTele==myPair(-1,-1))
	{
		return -1;
	}
	
	return teleTar[activeTele];
	
	
}

std::set< myPair >& MapClass::getTelePos()
{
	return telePos;
}

std::map< myPair , int >& MapClass::getTeleTar()
{
	return teleTar;
}



//void MapClass::doWeTele(int direction)
//{
//	int PendX=Player.x+sizeX;
//	int PendY=Player.y+sizeY;
//	
//	
//	for(auto& sub:telePos)
//	{
//		if( sub.i<beginI||sub.i>endI||sub.j<beginJ||sub.j>endJ )
//		{ continue; }
//						
//		startX= nowX + sizeX*(sub.j);
//		endX=startX+sizeX;
//		startY= nowY + sizeY*(sub.i);
//		endY=startY+sizeY;
//		
//		if(ifOverlap(x,PendX,y,PendY,startX,endX,startY,endY))
//		{
//			//callConfirmDia(direction);
//		}		
//		
//		
//	}
//	
//	
//}
void MapClass::doWeTele(int direction)
{
}

inline bool ifOverlap(int left1, int right1, int top1, int bottom1, int left2, int right2, int top2, int bottom2)
{
    if (right1 <= left2 || left1 >= right2 || bottom1 <= top2 || top1 >= bottom2)
	{
        return false;
    }
    
    return true;
}

void MapClass::roam()
{
	for(int i=0; i<roamers.size(); ++i)
	{
		int x=roamers[i].x+nowX;
		int y=roamers[i].y+nowY;
		if(x>=-1*sizeX&&x<=relX(1)&&y>=-1*sizeY&&y<=relY(1))
		{
			roamers[i].draw();
			roamers[i].move();
		}
					
	}
	for(int i=0; i<roamers.size(); ++i)
	{
		if(roamers[i].check())
		{
			activeRoamer=i;
		}
	}
	
}

void MapClass::removeDeco(myPair input)
{
	int i=input.i;
	int j=input.j;
	deco[i][j]=0;
	for(auto it =wall.begin(); it!=wall.end(); ++it)
	{
		if((*it)==input)
		{
			wall.erase(it);
			return;
		}
	}
}














