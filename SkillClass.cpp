#include "SkillClass.h"

#include "AudioManagerClass.h" 
SkillClass::SkillClass(LPCTSTR Name, std::function<void(FightStatus*)> Func, bool forWhom, LPCTSTR Path)
:
	path(Path),
	name(Name),
	func(Func),
	forPlayer(forWhom)
{
		
}

void SkillClass::doIt(FightStatus* target)
{
	if(forPlayer)
	{
		func(nullptr);
	}else
	{
		func(target);
	}
	
}


void SkillClass::doWithSound(FightStatus* target)
{
	if(forPlayer)
	{
		func(nullptr);
		if(path!=nullptr)
		{
			audioManager.play(path);
		}
	}else
	{
		func(target);
		if(path!=nullptr)
		{
			audioManager.play(path);
		}
	}
	
}


















