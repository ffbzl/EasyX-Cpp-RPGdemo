#include "cadet.h"
#include "RandomerClass.h"
#include "PlayerClass.h"
#include "BuffClass.h"
#include <iostream>
using std::cout;
using std::endl;

void Cadet::action()
{
	int size=skills.size();
	int pos=Randomer.getRandom(0,size-1);
	skills[pos]();
}

Cadet::Cadet()
{
	//skills.reserve(3);
	skills.push_back(
	[]
	{	
		audioManager.play("sounds/hit.wav");
		Sleep(30);
		Player.belongings.status.Phit(20);		
	}
	);
	
	skills.push_back(
	[]
	{			
		audioManager.play("sounds/sword.wav");
		Sleep(30);
		Player.belongings.status.Phit(20);
		Player.belongings.status.addBuff(getBleed5(1));
		FightMenu.say("只是静脉出血,冷静.");
	}
	);
	skills.push_back(
	[this]
	{				
		audioManager.play("sounds/armor.wav");
		Sleep(30);
		this->status.addBuff(getArmor15(1));
		FightMenu.say("其中一人缩在了盾后");
	}
	);
	
	
	status=FightStatus();
	name="杂鱼";
	pic=PicManager.getEnemyPic("Cadet");
	picM=PicManager.getEnemyMaskPic("Cadet");
}

void Cadet::reset()
{
	status=FightStatus(150,0,0);
}
