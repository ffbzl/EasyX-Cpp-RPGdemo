#include "Guard.h"
#include "RandomerClass.h"
#include "PlayerClass.h"
#include "BuffClass.h"
#include <iostream>
using std::cout;
using std::endl;

void Guard::action()
{
	int size=skills.size();
	int pos=Randomer.getRandom(0,size-1);
	skills[pos]();
}

Guard::Guard()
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
		audioManager.play("sounds/strike.wav");
		Sleep(30);
		Player.belongings.status.Phit(10);
		Player.belongings.status.addBuff(getWeaken10(1));
		FightMenu.say("你的手腕上被狠狠地来了一下");
		FightMenu.say("...天旋地转...");	
	}
	);
	skills.push_back(
	[this]
	{		
		audioManager.play("sounds/armor.wav");
		Sleep(30);
		this->status.addBuff(getArmor30(1));
		FightMenu.say("军士举起了盾");		
	}
	);
	
	
	status=FightStatus();
	name="碧桂园五星上将";
	pic=PicManager.getEnemyPic("Guard");
	picM=PicManager.getEnemyMaskPic("Guard");
}

void Guard::reset()
{
	status=FightStatus(200,10,0);
}
