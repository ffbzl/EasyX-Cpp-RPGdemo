#ifndef FIGHTSTATUS_H
#define FIGHTSTATUS_H
#include <vector> 
#include "BuffClass.h"

class FightStatus
{		
	public:
		std::vector<BuffClass> buffs;
		
		int hp;
		int maxhp;
		
		int def;
		
		int atk;
		
		FightStatus(int HP=100, int DEF=0, int ATK=0);
		int hit(int damage);
		void Phit(int damage);
		void heal(int value);
		void addBuff(BuffClass input);
		void checkBuff();
		void clearBuff();
};

#endif
