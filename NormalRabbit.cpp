#include "NormalRabbit.h"
#include "RandomerClass.h"
#include "PlayerClass.h"
#include "BuffClass.h"
#include <iostream>
using std::cout;
using std::endl;

void NormalRabbit::action()
{
	int size=skills.size();
	int pos=Randomer.getRandom(0,size-1);
	skills[pos]();
}

NormalRabbit::NormalRabbit()
{
	//skills.reserve(3);
	skills.push_back(
	[]
	{
		audioManager.play("sounds/hit.wav");
		Sleep(30);
		Player.belongings.status.Phit(10);				
	}
	);
	
	skills.push_back(
	[]
	{
		audioManager.play("sounds/sword.wav");
		Sleep(30);		
		Player.belongings.status.Phit(10);
		Player.belongings.status.addBuff(getBleed5(1));
		FightMenu.say("你在流血！");		
	}
	);
//	skills.push_back(
//	[this]
//	{
//		this->status.addBuff(getArmor15(1));
//	}
//	);
	
	
	status=FightStatus();
	name="不起眼的兔子";
	pic=PicManager.getEnemyPic("Rabbit");
	picM=PicManager.getEnemyMaskPic("Rabbit");
}

void NormalRabbit::reset()
{
	status=FightStatus(100,0,0);
}




















