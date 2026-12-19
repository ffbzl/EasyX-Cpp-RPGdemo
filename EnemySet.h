#ifndef ENEMYSET_H
#define ENEMYSET_H

#include "EnemyClass.h"
#include "TestEnemy.h"
#include "NormalRabbit.h"
#include "Cadet.h"

class EnemySet
{
	EnemyClass* first;
	EnemyClass* second;
	EnemyClass* third;
	
	NormalRabbit t1,t2,t3;
	Cadet cadet1,cadet2;
	
	public:
		EnemySet(EnemyClass* First=nullptr, EnemyClass* Second=nullptr, EnemyClass* Third=nullptr);
		void load();
		void testSet();
		void NRabbitFight();
		void finalFight1();
		void finalFight2();
		void finalFight3();
};

extern EnemySet EnemySets;
#endif
