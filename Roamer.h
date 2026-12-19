#ifndef ROAMER_H
#define ROAMER_H

#include <easyx.h>
#include <functional>
#include "ResClass.h"
class MapClass;



using u64=unsigned long long;

class Roamer
{
	using u64=unsigned long long;
	friend class MapClass;
	private:
		int row,col;
	
	public:
	std::function<void()> toFight;
	std::function<void()> bonus;
	MapClass * map;
	
	float rspeed = RSIZEX;
	u64 lastMove=0;
	
	IMAGE* pic[4];
	IMAGE* picM[4];
	int picNow=0;
	
	u64 lastTrigger=0;

	int direction=2;
	int distanceLeft=0;
	
	void changePic();
	void getDirection();
	void turnAway();
	bool shallWeStop();
	
	void move();
	void move(int step);
	void tryMove(int step);
	
	
		int x,y;
		bool isAlive=1;
		Roamer()=default;
		void respawn();
		void respawn(int row, int col);
		void draw();
		bool check();
		void lose();
		void getBonus();

};

Roamer getNormalRabbit(MapClass* map, int row, int col);

void finalControlInit();

extern Roamer finalFightControl;

#endif
