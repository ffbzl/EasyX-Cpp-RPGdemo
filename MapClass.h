
#ifndef MAPCLASS_H
#define MAPCLASS_H

#include <vector>
#include <easyx.h>
#include <functional>
#include <map>
#include <set>
#include "ResClass.h"
#include "PairClass.h"
#include "Chatter.h"
#include "Roamer.h"
class MapManagerClass;


//for Tiles, no mask bondage;
#define GRASS 0
#define FENCEV 1
#define FENCEH 2

//for Decoration array, have mask bondage;
#define EMPTY -1
#define STAR 0

class MapClass
{
	friend class PlayerClass;
	friend class Chatter;
	friend class Roamer;
	friend class MapManagerClass;
	private:		
		
		
		float rsizeX, rsizeY;
		
		
		
		std::vector< std::vector<int> > tiles;
		std::vector< std::vector<int> > deco; 
		
		std::vector< myPair > wall;
		std::vector< myPair > entities;
		std::vector< myPair > events;
		
		std::set< myPair > funcPos;
		
		std::set< myPair > telePos;
		std::map< myPair , int > teleTar;
		
	
		
		bool edgeStartX,edgeStartY;
		bool edgeEndX,edgeEndY; 
		bool edgeAny;
		
		IMAGE* toIMAGET(int tar);
		IMAGE* toIMAGED(int tar);
		IMAGE* toIMAGEDM(int tar);

		myPair whereWeTrigger();
		
		
		void roam();
		
	public:					
		int sizeX, sizeY;
		int nowX=0 , nowY=0; 
		int activeRoamer=0;
		std::vector < Roamer > roamers;
		std::vector< Chatter > chatters;
		
		int mapWid,mapHei;  //these are declared for the vector,  they're not exact pixel value
		
		int beginI,beginJ,endI,endJ;
		
		myPair activeTele={-1,-1};
		
		std::map< myPair , std::function<void()> > funcs;
		
		MapClass(int hei, int wid,float rsizex = RSIZEX, float rsizey = RSIZEY );

		
		void refresh();
		
		std::vector< std::vector<int> >& getTiles();
		std::vector< std::vector<int> >& getDeco();
		std::vector< myPair >& getWall();
		std::vector< myPair >& getEntities();
		std::vector< myPair >& getEvents();
		
		std::set< myPair >& getFuncPos(); 
		
		std::set< myPair >& getTelePos();
		std::map< myPair , int >& getTeleTar();
		
		std::map< myPair , std::function<void()> >& getFuncs();
		
		void draw();
		void isAtEdge();
		
		
		bool shallWeMoveMap(int direction);
		bool shallWeStop(int direction);
		
		std::function<void()> whatWeTrigger();
		void doWeTele(int direction);
		int getTeleTarget();
		
		void removeDeco(myPair input);
};

inline bool ifOverlap(int left1, int right1, int top1, int bottom1, int left2, int right2, int top2, int bottom2);



#endif
