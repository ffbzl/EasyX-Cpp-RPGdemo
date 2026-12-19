#include "FightStatus.h"
#include "FightMenuClass.h"

FightStatus::FightStatus(int HP, int DEF, int ATK)
: 	hp(HP),
	def(DEF),
	atk(ATK),
	maxhp(HP)
{
}

int FightStatus::hit(int damage)
{
	int lose=damage-def;
	if(lose<0)
	{
		lose=0;
	}
	hp-=lose;
	return damage-def;
}

void FightStatus::Phit(int damage)
{
	int lose=damage-def;
	if(lose<0)
	{
		lose=0;
	}
	hp-=lose;
	std::string str;
	str+="你受到了";
	str+=std::to_string(lose);
	str+="点伤害.";
	
	FightMenu.say(str.c_str());
}

void FightStatus::heal(int value)
{
	hp+=value;
	if(hp>maxhp)
	{
		hp=maxhp;
	}
}

void FightStatus::addBuff(BuffClass input)
{
	for(auto& x : buffs)
	{
		if(input.codeName==x.codeName)
		{
			x.lifeTime+=input.lifeTime;
			x.lifeTimeMax+=input.lifeTime;
			return;
		}
	}
	
	buffs.push_back(input);
}

void FightStatus::checkBuff()
{
	for(auto it=buffs.begin(); it!=buffs.end(); )
	{
		if((*it).lifeTime<=0)
		{
			(*it).leave(this);
			it=buffs.erase(it);
		}else
		{				
		++it;
		}
	}
}

void FightStatus::clearBuff()
{
	buffs.clear();
}

















