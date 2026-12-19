#ifndef BELONGINGSCLASS_H
#define BELONGINGSCLASS_H

#include <vector>
#include "SkillClass.h"
#include "FightStatus.h"
#include "StateMach.h"

class BelongingsClass
{
	public:
		FightStatus status;
		
		std::vector<SkillClass> skills;
		//std::vector<SkillClass> items;
		
		void loseDEF(int value);
		void hit(int damage);
		void death();
		
	
};

BelongingsClass playerSkillsInit();

#endif
