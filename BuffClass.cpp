#include "BuffClass.h"
#include "FightStatus.h"
#include <iostream>
using std::cout;
using std::endl;

BuffClass::BuffClass(std::function<void(FightStatus*,int)> Func, int lifetime, int codename)
:    func(Func),
	 lifeTime(lifetime),
	 lifeTimeMax(lifetime),
	 codeName(codename)
	{
		
	}


void BuffClass::online(FightStatus* target)
{
	func(target,1);
}

void BuffClass::keep(FightStatus* target)
{
	func(target,0);
}

void BuffClass::leave(FightStatus* target)
{
	func(target,-1);
}

void BuffClass::check(FightStatus* target)
{//this might seemed chaotic , but it's really reasonable
	if(lifeTime==lifeTimeMax)
	{
		online(target);
	}else
	{
		keep(target);
	}
	
	lifeTime--;

}

BuffClass getWeaken10(int lifeTime)
{
	BuffClass ret(weaken10,lifeTime,WEAKEN10);
	
	return ret;
}

BuffClass getWeaken30(int lifeTime)
{
	BuffClass ret(weaken30,lifeTime,WEAKEN30);
	
	return ret;
}

BuffClass getBleed5(int lifeTime)
{
	BuffClass ret(bleed5,lifeTime,BLEED5);
	
	return ret;
}


BuffClass getBleed20(int lifeTime)
{
	BuffClass ret(bleed20,lifeTime,BLEED20);
	
	return ret;
}

BuffClass getBleed30(int lifeTime)
{
	BuffClass ret(bleed30,lifeTime,BLEED30);
	
	return ret;
}

BuffClass getArmor15(int lifeTime)
{
	BuffClass ret(armor15,lifeTime,ARMOR15);
	cout<<"did2@"<<endl;
	return ret;
}

BuffClass getArmor30(int lifeTime)
{
	BuffClass ret(armor30,lifeTime,ARMOR30);
	
	return ret;
}

BuffClass getStrength15(int lifeTime)
{
	BuffClass ret(strength15,lifeTime,STRENGTH15);
	
	return ret;
}

BuffClass getStrength30(int lifeTime)
{
	BuffClass ret(strength30,lifeTime,STRENGTH30);
	
	return ret;
}




void weaken10(FightStatus* target, int act)
{
	switch(act)
	{
		case 1:
			target->def-=10;
			break;
		case 0:
			
			break;
		case -1:
			target->def+=10;
			break;	
	}		
}

void weaken30(FightStatus* target, int act)
{
	switch(act)
	{
		case 1:
			target->def-=30;
			break;
		case 0:
			
			break;
		case -1:
			target->def+=30;
			break;	
	}		
}

void bleed5(FightStatus* target, int act)
{
	switch(act)
	{
		case 1:
			target->hp-=5;
			break;
		case 0:
			target->hp-=5;
			break;
		case -1:
			
			break;	
	}
}

void bleed20(FightStatus* target, int act)
{
	switch(act)
	{
		case 1:
			target->hp-=20;
			break;
		case 0:
			target->hp-=20;
			break;
		case -1:
			
			break;	
	}
}

void bleed30(FightStatus* target, int act)
{
	switch(act)
	{
		case 1:
			target->hp-=30;
			break;
		case 0:
			target->hp-=30;
			break;
		case -1:
			
			break;	
	}
}

void armor15(FightStatus* target, int act)
{
	switch(act)
	{
		case 1:
			target->def+=15;
			break;
		case 0:
			
			break;
		case -1:
			target->def-=15;
			break;	
	}
}

void armor30(FightStatus* target, int act)
{
	switch(act)
	{
		case 1:
			target->def+=30;
			break;
		case 0:
			
			break;
		case -1:
			target->def-=30;
			break;	
	}
}

void strength15(FightStatus* target, int act)
{
	switch(act)
	{
		case 1:
			target->atk+=15;
			break;
		case 0:
			
			break;
		case -1:
			target->atk-=15;
			break;	
	}
}

void strength30(FightStatus* target, int act)
{
	switch(act)
	{
		case 1:
			target->atk+=30;
			break;
		case 0:
			
			break;
		case -1:
			target->atk-=30;
			break;	
	}
}




