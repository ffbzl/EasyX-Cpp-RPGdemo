#include "Archer.h"
#include "RandomerClass.h"
#include "PlayerClass.h"
#include "BuffClass.h"
#include <iostream>
using std::cout;
using std::endl;

void Archer::action()
{
	int size=skills.size();
	int pos=Randomer.getRandom(0,size-1);
	skills[pos]();
}

Archer::Archer()
{
	//skills.reserve(3);
	skills.push_back(
	[]
	{		
		audioManager.play("sounds/bow.wav");
		Sleep(30);
		Player.belongings.status.Phit(30);		
	}
	);
	
	skills.push_back(
	[]
	{		
		audioManager.play("sounds/bow.wav");
		Sleep(30);
		Player.belongings.status.Phit(10);
		Player.belongings.status.addBuff(getBleed20(1));
		FightMenu.say("血止不住地流...");		
	}
	);
	skills.push_back(
	[this]
	{		
		audioManager.play("sounds/armor.wav");
		Sleep(30);
		this->status.addBuff(getStrength15(1));	
	}
	);
	
	
	status=FightStatus();
	name="持弓军士";
	pic=PicManager.getEnemyPic("Archer");
	picM=PicManager.getEnemyMaskPic("Archer");
}

void Archer::reset()
{
	status=FightStatus(150,-10,0);
}

