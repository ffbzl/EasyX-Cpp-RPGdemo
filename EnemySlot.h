#ifndef ENEMYSLOT_H
#define ENEMYSLOT_H

#include <easyx.h>
#include "EnemyClass.h"
#include "drawFuncs.h"

class EnemySlot
{	
	friend class FightMenuClass;
	protected:
		float rBuffX=0.04;
		void drawBuff();
		void drawDamage();

	public:
		int left,top;
		
		EnemyClass* enemy;
		
		bool isAlive=false;
		
		float rSizeX=0.15,rSizeY=0.15;
		
		EnemySlot()=default;
		EnemySlot(int Left, int Top);
		
		void resize(int Left, int Top);
		void draw();
		void highLight();

};




#endif
