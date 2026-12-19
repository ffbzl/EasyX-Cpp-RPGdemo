#ifndef SKILLCLASS_H
#define SKILLCLASS_H

#include <functional>
#include <easyx.h>
#include "EnemyClass.h"
#include "FightStatus.h"

class SkillClass
{
	public:
		LPCTSTR name;
		std::function<void(FightStatus*)> func;
		bool forPlayer = false;
		LPCTSTR path;
		
	
		SkillClass() = default;
		SkillClass(LPCTSTR Name, std::function<void(FightStatus*)> Func, bool forWhom=false, LPCTSTR Path=nullptr);
		void doIt(FightStatus* target);
		void doWithSound(FightStatus* target);
		
};

#endif
