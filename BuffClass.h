#ifndef BUFFCLASS_H
#define BUFFCLASS_H

#include <functional>
class FightStatus;

#define WEAKEN10 0
#define WEAKEN30 1
#define BLEED5 1101
#define BLEED20 2
#define BLEED30 3
#define ARMOR15 4
#define ARMOR30 5
#define STRENGTH15 6
#define STRENGTH30 7
 
class BuffClass
{
	public:
		std::function<void(FightStatus*,int)> func;
		int lifeTime=0;
		int lifeTimeMax=0; 
		int codeName=0;
	
		BuffClass(std::function<void(FightStatus*,int)> Func, int lifetime, int codename);
		void online(FightStatus* target);
		void keep(FightStatus* target);
		void leave(FightStatus* target);
		void check(FightStatus* target);
};

BuffClass getWeaken10(int lifeTime);
BuffClass getWeaken30(int lifeTime);
BuffClass getBleed5(int lifeTime);
BuffClass getBleed20(int lifeTime);
BuffClass getBleed30(int lifeTime);
BuffClass getArmor15(int lifeTime);
BuffClass getArmor30(int lifeTime);
BuffClass getStrength15(int lifeTime);
BuffClass getStrength30(int lifeTime);



void weaken10(FightStatus* target ,int act);
void weaken30(FightStatus* target, int act);
void bleed5(FightStatus* target, int act);
void bleed20(FightStatus* target, int act);
void bleed30(FightStatus* target, int act);
void armor15(FightStatus* target, int act);
void armor30(FightStatus* target, int act);
void strength15(FightStatus* target, int act);
void strength30(FightStatus* target, int act);

#endif
