#ifndef ENEMYCLASS_H
#define ENEMYCLASS_H

#include <easyx.h>
#include "PicManagerClass.h"
#include "FightStatus.h"
#include "AudioManagerClass.h" 


class EnemyClass
{
	public:
		FightStatus status;
		
		LPCTSTR name;

		IMAGE* pic;
		IMAGE* picM;
		
		FightStatus* getStatus();
		
		bool isAlive = true;
		
		EnemyClass()=default; 
		virtual void action();
		void hit(int damage);
		void death();
		virtual void reset()=0;
		
//		EnemyClass(
//		LPCTSTR inName = "something",
//		int inHP = 100,
//		int pos = 0,
//		IMAGE* inPic = PicManager.getImage(0),
//		int inATK = 30,
//		int inDEF = 0
//		);
};

#endif
