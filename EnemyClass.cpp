#include "EnemyClass.h"
#include "FightMenuClass.h"
#include "PlayerClass.h"

FightStatus* EnemyClass::getStatus()
{
	return &status;
}

void EnemyClass::action()
{
	Player.belongings.status.hit(15);
	int damage=15-Player.belongings.status.def;
	std::string str;
	str+="你受到了";
	str+=std::to_string(damage);
	str+="点伤害";
	FightMenu.say(str.c_str());
}

void EnemyClass::hit(int damage)
{
	bool isKilled = status.hit(damage);
	if(isKilled)
	{
		death();
	}
}

void EnemyClass::death()
{
	isAlive=false;
}

//
//EnemyClass::EnemyClass(
//		LPCTSTR inName,
//		int inHP,
//		int pos,
//		IMAGE* inPic,
//		int inATK,
//		int inDEF
//		):
//			name(inName),
//			hp(inHP),
//			position(pos),
//			pic(inPic),
//			atk(inATK),
//			def(inDEF)
//		{
//			
//		}

