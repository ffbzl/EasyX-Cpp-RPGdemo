#ifndef PLAYERCLASS_H
#define PLAYERCLASS_H

#include <easyx.h>
#include <vector>
#include "ResClass.h"
#include "MapClass.h"
#include "AnimationClass.h"
#include "BelongingsClass.h"

#define STOP 111
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3
#define L_U 4
#define L_D 5
#define R_U 6
#define R_D 7

using u64 = unsigned long long;

class PlayerClass
{
	friend class MapClass;
	friend class Chatter;
	private:
		float rsizeX = 	RSIZEX, rsizeY = RSIZEY;
		int sizeX, sizeY;
		
		IMAGE* pic[4]; 
		IMAGE* picM[4];
		
		std::vector < AnimationClass > ani;		
		
		float rspeed = RSIZEX;
		int speed;
		int speedTimes=1; 
		u64 lastMove;
		
		int picNow=DOWN;
		int aniNow=-1;
		
		
		
		
	public:
		BelongingsClass belongings;
		MapClass* mapNow;
		int mapCode=0;
		int x=0,y=0;// xy为左上角坐标，非中心点 
		PlayerClass();
		~PlayerClass() = default;
				
		void AnimationInit();
		
		void refresh();
		void draw();
		
		void move();
		void move(int direction, int step);
		
		void movePlayer(int direction, int step);
		void moveMap(int direction, int step);
		
		void changePic(int direction);
		void enterMap(int resX,int resY,MapClass* mapTarget, int mapcode);
		

		void belongingsInit();
		std::function<void()> interact();
		

};

extern PlayerClass Player;
#endif
