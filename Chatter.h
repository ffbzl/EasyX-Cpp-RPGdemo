#ifndef CHATTER_H
#define CHATTER_H

#include <functional>
#include "DiaMenuClass.h"
#include "drawFuncs.h"
#include "PairClass.h"

class Chatter
{
	friend class MapClass;
	public:
		Chatter(int Row, int Col);
		~Chatter()=default;
		
		bool isActive=false;
		
		int row,column;
		IMAGE* pic[4];
		IMAGE* picM[4];
		DiaMenuClass* dia;
		void draw();
		void drawWithDirection();
		void active();
		bool find(myPair input);
	
};


Chatter getHomeChatter(int i, int j);
Chatter getGuider(int i, int j);
#endif
