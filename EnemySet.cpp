#include "EnemySet.h"
#include "FightMenuClass.h"
#include "Archer.h"
#include "Guard.h"
#include "Cadet.h"

EnemySet::EnemySet(EnemyClass* First, EnemyClass* Second, EnemyClass* Third)
:first(First),second(Second),third(Third)
{
}

void EnemySet::load()
{
	FightMenu.input(first,second,third);
}

void EnemySet::testSet()
{
	TestEnemy t;
	FightMenu.input(&t,&t,nullptr);
}

void EnemySet::NRabbitFight()
{
	
	t1.reset();
	t2.reset();
	t3.reset();
	FightMenu.input(&t1,&t2,&t3);
}

void EnemySet::finalFight1()
{	
	cadet1.reset();
	cadet2.reset();
	FightMenu.noRetreat();
	FightMenu.input(&cadet1,&cadet2,nullptr);
}

void EnemySet::finalFight2()
{
	static Archer e2;
	static Guard e1,e3;
	e1.reset();
	e2.reset();
	e3.reset();
	FightMenu.noRetreat();
	FightMenu.input(&e1,&e2,&e3);
}

void EnemySet::finalFight3()
{
	static Archer e2,e3;
	static Guard e1;
	e1.reset();
	e2.reset();
	e3.reset();
	FightMenu.noRetreat();
	FightMenu.input(&e1,&e2,&e3);
}































